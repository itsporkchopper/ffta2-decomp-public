#!/bin/sh
# Check and prepare the native port's toolchain (docs/native/design.md).
#
#   sh tools/native/setup.sh
#
# Needs clang, cmake, ninja, python3, pkg-config and SDL3.
# On macOS: `brew install sdl3 cmake ninja pkgconf`.
# Creates extern/native-venv with pycparser. Safe to rerun.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
fail=0
for tool in clang cmake ninja python3; do
  if command -v "$tool" >/dev/null 2>&1; then
    echo "ok   $tool: $(command -v "$tool")"
  else
    echo "MISSING $tool" >&2
    fail=1
  fi
done
if ! command -v pkg-config >/dev/null 2>&1; then
  echo "MISSING pkg-config (brew install pkgconf)" >&2
  fail=1
elif sdl_version=$(pkg-config --modversion sdl3 2>/dev/null); then
  echo "ok   SDL3 $sdl_version"
else
  echo "MISSING SDL3 in pkg-config (brew install sdl3 or check PKG_CONFIG_PATH)" >&2
  fail=1
fi
[ "$fail" -eq 0 ] || exit "$fail"
venv=extern/native-venv
if [ ! -x "$venv/bin/python" ]; then
  python3 -m venv "$venv"
fi
"$venv/bin/python" -m pip install --quiet --disable-pip-version-check 'pycparser==2.22'
echo "ok   pycparser $("$venv/bin/python" -c 'import pycparser; print(pycparser.__version__)') in $venv"
