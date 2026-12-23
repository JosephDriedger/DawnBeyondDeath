#!/bin/bash
# Builds the Mac version of Dawn Beyond Death: a Shipping .app and a disk image. Run it on a Mac (see README.md here).
#
#   Tools/mac/build_mac.sh            build only
#   Tools/mac/build_mac.sh --push     build, then upload both to itch.io (butler must be installed and logged in)
#
# UE_ROOT  the engine folder   (default: /Users/Shared/Epic Games/UE_5.8)
# VERSION  the version number  (default: 1.0.0)
# Written for macOS's own bash 3.2.
set -euo pipefail

UE_ROOT="${UE_ROOT:-/Users/Shared/Epic Games/UE_5.8}"
VERSION="${VERSION:-1.0.0}"
ITCH_TARGET="josephdriedger/dawn-beyond-death"
REPO="$(cd "$(dirname "$0")/../.." && pwd)"
PROJECT="$REPO/Dawn_Beyond_Death/Dawn_Beyond_Death.uproject"
OUT="$REPO/Builds/Mac"
PUSH=0
if [ "${1:-}" = "--push" ]; then PUSH=1; fi

fail() { echo "ERROR: $*" >&2; exit 1; }

# ── checks, before anything slow ─────────────────────────────────────────────
[ "$(uname -s)" = "Darwin" ] || fail "this has to run on a Mac"
[ "$(uname -m)" = "arm64" ] || fail "this needs an Apple Silicon Mac (M1 or later)"
[ -f "$UE_ROOT/Engine/Build/BatchFiles/RunUAT.sh" ] || fail "Unreal 5.8 not found in $UE_ROOT (set UE_ROOT)"
[ -f "$PROJECT" ] || fail "project not found: $PROJECT"
xcodebuild -version || fail "Xcode is not set up: install it, open it once, then run: sudo xcode-select -s /Applications/Xcode.app"
xcrun metal --version >/dev/null 2>&1 || fail "the Metal compiler is missing: run: xcodebuild -downloadComponent MetalToolchain"
if head -c 40 "$REPO/Dawn_Beyond_Death/Content/Maps/Lvl_MainMenu.umap" | grep -q "git-lfs"; then
	fail "the game's files are only Git LFS pointers: run: git lfs install && git lfs pull"
fi
if [ "$PUSH" = 1 ]; then command -v butler >/dev/null || fail "butler is not installed"; fi
FREE_GB=$(df -g "$REPO" | awk 'NR==2 {print $4}')
[ "$FREE_GB" -ge 40 ] || fail "only $FREE_GB GB free; keep at least 40 GB free for the build"

# ── build, cook, package ─────────────────────────────────────────────────────
# Only this script's own output is cleared.
rm -rf "$OUT"
mkdir -p "$OUT"
"$UE_ROOT/Engine/Build/BatchFiles/RunUAT.sh" BuildCookRun -project="$PROJECT" -platform=Mac -clientconfig=Shipping \
	-specifiedarchitecture=arm64 -build -cook -stage -pak -package -archive -archivedirectory="$OUT/archive" \
	-nodebuginfo -utf8output -unattended -nop4

APP="$(find "$OUT/archive" -maxdepth 3 -name '*.app' -type d -print -quit)"
[ -n "$APP" ] || fail "the build finished but left no .app in $OUT/archive"
[ -n "$(find "$APP" \( -name '*.pak' -o -name '*.ucas' \) -print -quit)" ] || fail "$APP has no game content in it"
codesign --verify --deep --strict "$APP" || fail "the app's signature is not valid"

# ── disk image ───────────────────────────────────────────────────────────────
mkdir -p "$OUT/app" "$OUT/dmg"
ditto "$APP" "$OUT/app/Dawn Beyond Death.app"
STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT
ditto "$APP" "$STAGE/Dawn Beyond Death.app"
ln -s /Applications "$STAGE/Applications"
DMG="$OUT/dmg/DawnBeyondDeath-$VERSION.dmg"
hdiutil create -volname "Dawn Beyond Death" -srcfolder "$STAGE" -format UDZO -ov "$DMG"
hdiutil verify "$DMG"
echo "Built: $OUT/app/Dawn Beyond Death.app"
echo "Built: $DMG"

# ── itch.io ──────────────────────────────────────────────────────────────────
if [ "$PUSH" = 1 ]; then
	butler push --userversion "$VERSION" "$OUT/app" "$ITCH_TARGET:mac"
	butler push --userversion "$VERSION" "$OUT/dmg" "$ITCH_TARGET:mac-installer"
fi
