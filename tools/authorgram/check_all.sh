#!/usr/bin/env bash
# Runs every AuthorGram check that does not need the full Telegram build.
set -euo pipefail

cd "$(dirname "$0")/../.."
build="${AUTHORGRAM_CORE_BUILD:-out/authorgram-core-tests}"
baseline="${AUTHORGRAM_PROTO_BASELINE:-origin/main}"

have() {
	if command -v "$1" >/dev/null; then
		return 0
	fi
	echo "$1 is not installed; skipping $2 (CI runs it)." >&2
	return 1
}

if [ ! -f "$build/compile_commands.json" ]; then
	cmake -S tools/authorgram/core_tests -B "$build" -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
fi
cmake --build "$build"
"$build/test_authorgram"
warnings="${AUTHORGRAM_WARNINGS_BUILD:-out/authorgram-core-warnings}"
if [ ! -f "$warnings/CMakeCache.txt" ]; then
	cmake -S tools/authorgram/core_tests -B "$warnings" -G Ninja \
		-DCMAKE_CXX_FLAGS="-Wall -Wextra -Wno-unused-parameter -Wno-switch -Wno-missing-field-initializers -Wno-sign-compare -Wno-deprecated -Wno-deprecated-this-capture -Wrange-loop-construct"
fi
if cmake --build "$warnings" 2>&1 | grep -E 'SourceFiles/authorgram/.*warning:'; then
	echo "AuthorGram code has warnings that fail the Linux build." >&2
	exit 1
fi
(cd proto && buf lint && buf format --diff --exit-code)
bash tools/authorgram/proto_breaking.sh "$baseline"
python3 tools/authorgram/release.py compat --baseline "$baseline"
uv lock --quiet --script tools/authorgram/codegen/generate.py --check
uv run --quiet --locked tools/authorgram/codegen/generate.py --check
uv run --quiet --with jinja2==3.1.6 python -m unittest discover -s tools/authorgram/tests
python3 tools/authorgram/check_style.py
uvx --quiet ruff@0.16.10 format --check tools/authorgram
uvx --quiet ruff@0.16.10 check --quiet tools/authorgram
if have shellcheck "the shell script lint"; then
	git ls-files -z 'tools/authorgram/*.sh' 'packaging/**/*.sh' tools/authorgram/githooks/commit-msg \
		| xargs -0 shellcheck
fi
git ls-files -z '.github/workflows/authorgram-*.yml' 'packaging/**/*.yml' 'packaging/**/*.yaml' \
	crowdin.yml tools/authorgram/yamllint.yml tools/authorgram/zizmor.yml \
	| xargs -0 uvx --quiet yamllint@1.37.1 --strict -c tools/authorgram/yamllint.yml
if have npx "the documentation lint"; then
	npx --yes markdownlint-cli2@0.19.1 --config tools/authorgram/authorgram.markdownlint-cli2.jsonc \
		'docs/authorgram/**/*.md' BRANDING.md README.md >/dev/null
fi
python3 tools/authorgram/check_file_size.py
python3 tools/authorgram/check_boundaries.py
python3 tools/authorgram/check_hook_namespaces.py
python3 tools/authorgram/check_includes.py
python3 tools/authorgram/check_sources.py
python3 tools/authorgram/check_packaging.py
python3 tools/authorgram/upstream_budget.py
python3 tools/authorgram/check_features.py
if have actionlint "the workflow lint"; then
	actionlint .github/workflows/authorgram-*.yml
	uvx --quiet zizmor@1.30.1 --offline --quiet --config tools/authorgram/zizmor.yml .github/workflows/authorgram-*.yml
fi
if [ "${AUTHORGRAM_SKIP_TIDY:-0}" != 1 ]; then
	python3 tools/authorgram/run_clang_tidy.py -p "$build" \
		--clang-tidy "uvx --quiet --from clang-tidy==21.1.1 clang-tidy"
fi
if [ "${AUTHORGRAM_SKIP_SANITIZERS:-0}" != 1 ]; then
	sanitize="${AUTHORGRAM_SANITIZE_BUILD:-out/authorgram-core-sanitize}"
	if [ ! -f "$sanitize/CMakeCache.txt" ]; then
		cmake -S tools/authorgram/core_tests -B "$sanitize" -G Ninja -DCMAKE_BUILD_TYPE=Debug \
			-DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=undefined" \
			-DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
	fi
	cmake --build "$sanitize"
	ASAN_OPTIONS=detect_leaks=0:abort_on_error=1 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
		"$sanitize/test_authorgram"
fi
echo "All local AuthorGram checks passed."
