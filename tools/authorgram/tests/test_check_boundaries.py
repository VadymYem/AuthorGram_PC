import contextlib
import io
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import check_boundaries

POLICY = {
    "schema_version": 1,
    "source_root": "src/",
    "owned_prefix": "authorgram/",
    "app_prefixes": ["styles/"],
    "modules": {
        "authorgram/schema/": {
            "own": ["authorgram/schema/", "authorgram/core/options.h"],
            "app": False,
            "libraries": True,
        },
        "authorgram/ports/": {
            "own": ["authorgram/ports/", "authorgram/schema/"],
            "app": False,
            "libraries": False,
        },
        "authorgram/": {"own": ["authorgram/"], "app": True, "libraries": True},
    },
}


class CheckBoundariesTest(unittest.TestCase):
    def setUp(self):
        self._temp = tempfile.TemporaryDirectory()
        self.root = Path(self._temp.name)
        subprocess.run(["git", "init", "-q"], cwd=self.root, check=True)
        self.write("src/data/data_session.h", "")
        self.policy = self.root / "policy.json"
        self.policy.write_text(json.dumps(POLICY), encoding="utf-8")

    def tearDown(self):
        self._temp.cleanup()

    def write(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def run_check(self):
        output = io.StringIO()
        with contextlib.redirect_stdout(output), contextlib.redirect_stderr(output):
            code = check_boundaries.main(["--root", str(self.root), "--policy", str(self.policy)])
        return code, output.getvalue()

    def test_allowed_includes_pass(self):
        self.write(
            "src/authorgram/schema/a.h",
            '#include "authorgram/schema/b.h"\n#include "authorgram/core/options.h"\n'
            '#include "base/basic_types.h"\n#include <QtCore/QString>\n',
        )
        self.write("src/authorgram/ports/p.h", '#include "authorgram/schema/a.h"\n')
        self.write("src/authorgram/chats/legacy.cpp", '#include "data/data_session.h"\n')
        code, output = self.run_check()
        self.assertEqual(code, 0, output)

    def test_layers_may_not_include_other_modules(self):
        self.write("src/authorgram/ports/p.h", '#include "authorgram/adapters/x.h"\n')
        code, output = self.run_check()
        self.assertEqual(code, 1)
        self.assertIn('authorgram/ports/p.h: includes "authorgram/adapters/x.h"', output)

    def test_exact_file_allowance_does_not_open_the_directory(self):
        self.write("src/authorgram/schema/a.h", '#include "authorgram/core/registry.h"\n')
        code, _ = self.run_check()
        self.assertEqual(code, 1)

    def test_upstream_headers_are_detected_by_existence(self):
        self.write("src/authorgram/schema/a.h", '#include "data/data_session.h"\n')
        code, output = self.run_check()
        self.assertEqual(code, 1)
        self.assertIn("may not know upstream code", output)

    def test_generated_styles_count_as_upstream(self):
        self.write("src/authorgram/schema/a.h", '#include "styles/style_chat.h"\n')
        code, _ = self.run_check()
        self.assertEqual(code, 1)

    def test_libraries_can_be_forbidden(self):
        self.write("src/authorgram/ports/p.h", '#include "base/basic_types.h"\n')
        code, output = self.run_check()
        self.assertEqual(code, 1)
        self.assertIn("may not use libraries", output)

    def test_owned_files_need_a_module(self):
        modules = {k: v for k, v in POLICY["modules"].items() if k != "authorgram/"}
        self.policy.write_text(json.dumps(dict(POLICY, modules=modules)), encoding="utf-8")
        self.write("src/authorgram/fresh/area.cpp", '#include "authorgram/schema/a.h"\n')
        self.write("src/history/history.cpp", '#include "authorgram/fresh/area.h"\n')
        code, output = self.run_check()
        self.assertEqual(code, 1)
        self.assertIn("authorgram/fresh/area.cpp: no module rule covers this file", output)
        self.assertNotIn("history/history.cpp", output)

    def test_rejects_missing_owned_prefix(self):
        broken = {k: v for k, v in POLICY.items() if k != "owned_prefix"}
        self.policy.write_text(json.dumps(broken), encoding="utf-8")
        code, _ = self.run_check()
        self.assertEqual(code, 2)

    def test_rejects_malformed_policy(self):
        broken = dict(POLICY, modules={"authorgram": {"own": [], "app": True, "libraries": True}})
        self.policy.write_text(json.dumps(broken), encoding="utf-8")
        code, _ = self.run_check()
        self.assertEqual(code, 2)


if __name__ == "__main__":
    unittest.main()
