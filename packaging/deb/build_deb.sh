#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: $0 <binary_path> <version> <build_number> <output_deb_path>" >&2
    exit 1
}

if [ "$#" -ne 4 ]; then
    usage
fi

BINARY_PATH="$1"
RAW_VERSION="$2"
RAW_BUILD_NUMBER="$3"
OUTPUT_DEB="$4"

if [ -z "$BINARY_PATH" ] || [ -z "$RAW_VERSION" ] || [ -z "$RAW_BUILD_NUMBER" ] || [ -z "$OUTPUT_DEB" ]; then
    usage
fi

if [ ! -f "$BINARY_PATH" ]; then
    echo "Error: Binary not found at '$BINARY_PATH'" >&2
    exit 1
fi

if ! command -v dpkg-deb >/dev/null 2>&1; then
    echo "Error: dpkg-deb is required to build the .deb package" >&2
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
ICON_256="$REPO_ROOT/Telegram/Resources/art/icon256.png"
ICON_512="$REPO_ROOT/Telegram/Resources/art/icon512.png"

if [ ! -f "$ICON_256" ]; then
    echo "Error: Missing 256x256 icon at '$ICON_256'" >&2
    exit 1
fi

if [ ! -f "$ICON_512" ]; then
    echo "Error: Missing 512x512 icon at '$ICON_512'" >&2
    exit 1
fi

# Sanitize version and build number for dpkg policy compliance.
CLEAN_VERSION="$(printf '%s' "$RAW_VERSION" | sed 's/^[vV]//; s/[^0-9A-Za-z.+~]/./g; s/\.\.*/./g; s/^\.//; s/\.$//')"
case "$CLEAN_VERSION" in
    [0-9]*) ;;
    *) CLEAN_VERSION="0.${CLEAN_VERSION:-0}" ;;
esac

CLEAN_BUILD="$(printf '%s' "$RAW_BUILD_NUMBER" | tr -cd '0-9A-Za-z.+~')"
if [ -z "$CLEAN_BUILD" ]; then
    CLEAN_BUILD="1"
fi

DEB_VERSION="${CLEAN_VERSION}-${CLEAN_BUILD}"

STAGE_DIR="$(mktemp -d)"
trap 'rm -rf "$STAGE_DIR"' EXIT
chmod 0755 "$STAGE_DIR"

install -d -m 0755 \
    "$STAGE_DIR/DEBIAN" \
    "$STAGE_DIR/usr/bin" \
    "$STAGE_DIR/usr/share/applications" \
    "$STAGE_DIR/usr/share/icons/hicolor/256x256/apps" \
    "$STAGE_DIR/usr/share/icons/hicolor/512x512/apps"

install -m 0755 "$BINARY_PATH" "$STAGE_DIR/usr/bin/authorgram"
install -m 0644 "$ICON_256" "$STAGE_DIR/usr/share/icons/hicolor/256x256/apps/authorgram.png"
install -m 0644 "$ICON_512" "$STAGE_DIR/usr/share/icons/hicolor/512x512/apps/authorgram.png"

cat >"$STAGE_DIR/usr/share/applications/authorgram.desktop" <<'EOF'
[Desktop Entry]
Name=AuthorGram
Comment=AuthorGram Desktop messaging client
TryExec=/usr/bin/authorgram
Exec=/usr/bin/authorgram -- %u
Icon=authorgram
Terminal=false
StartupWMClass=authorgram
Type=Application
Categories=Chat;Network;InstantMessaging;Qt;
MimeType=x-scheme-handler/tg;x-scheme-handler/tonsite;
Keywords=tg;chat;im;messaging;messenger;telegram;authorgram;
EOF
chmod 0644 "$STAGE_DIR/usr/share/applications/authorgram.desktop"

cat >"$STAGE_DIR/DEBIAN/control" <<EOF
Package: authorgram
Version: ${DEB_VERSION}
Section: net
Priority: optional
Architecture: amd64
Maintainer: AuthorGram <support@authorche.top>
Homepage: https://authorche.top/authorgram
Depends: libc6 (>= 2.28), libstdc++6, libglib2.0-0, libx11-6
Description: AuthorGram Desktop messaging client
EOF
chmod 0644 "$STAGE_DIR/DEBIAN/control"

cat >"$STAGE_DIR/DEBIAN/postinst" <<'EOF'
#!/bin/sh
set -e
if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database -q /usr/share/applications || true
fi
if command -v gtk-update-icon-cache >/dev/null 2>&1; then
    gtk-update-icon-cache -q -t -f /usr/share/icons/hicolor || true
fi
exit 0
EOF
chmod 0755 "$STAGE_DIR/DEBIAN/postinst"

cat >"$STAGE_DIR/DEBIAN/postrm" <<'EOF'
#!/bin/sh
set -e
if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database -q /usr/share/applications || true
fi
if command -v gtk-update-icon-cache >/dev/null 2>&1; then
    gtk-update-icon-cache -q -t -f /usr/share/icons/hicolor || true
fi
exit 0
EOF
chmod 0755 "$STAGE_DIR/DEBIAN/postrm"

if command -v desktop-file-validate >/dev/null 2>&1; then
    desktop-file-validate "$STAGE_DIR/usr/share/applications/authorgram.desktop"
fi

mkdir -p "$(dirname "$OUTPUT_DEB")"
dpkg-deb --root-owner-group --build "$STAGE_DIR" "$OUTPUT_DEB"
dpkg-deb --info "$OUTPUT_DEB" >/dev/null
