#!/bin/sh
# Bootstrap a fresh checkout (macOS arm64 or Linux x86_64): fetch the build
# tools into tools/bin/, clone decomp-permuter, then configure and build.
#
# ROM and compiler, first match wins:
#   baserom.nds            already present; or FFTA2_ROM=/path; or unpacked
#                          from blobs/baserom.nds.xz (SHA-1 checked below)
#   tools/bin/mwccarm/2.0/sp1p5/   already present; or FFTA2_MWCC=/path; or
#                          unpacked from blobs/mwccarm-2.0-sp1p5.tar.xz
#
# System packages: python3, ninja, arm-none-eabi binutils (as, objdump), git,
# curl. Debian/Ubuntu: apt-get install -y ninja-build binutils-arm-none-eabi
set -e
cd "$(dirname "$0")/.."

ROM_SHA1=7ec7646c527be6af87e3c7ab0ed454f952842001
WIBO_VER=1.2.0
DSD_VER=v0.12.1
OBJDIFF_VER=v3.8.2
PERMUTER_REV=8556c81

case "$(uname -s)-$(uname -m)" in
  Darwin-arm64) WIBO=wibo-macos; DSD=dsd-macos-arm64; OBJDIFF=objdiff-cli-macos-arm64 ;;
  Darwin-x86_64) WIBO=wibo-macos; DSD=dsd-macos-x86_64; OBJDIFF=objdiff-cli-macos-x86_64 ;;
  Linux-x86_64) WIBO=wibo-x86_64; DSD=dsd-linux-x86_64; OBJDIFF=objdiff-cli-linux-x86_64 ;;
  *) echo "unsupported host $(uname -s)-$(uname -m)" >&2; exit 1 ;;
esac

fetch() { # url dest
  [ -x "$2" ] && return 0
  echo "fetch $1"
  curl -fsSL -o "$2" "$1"
  chmod +x "$2"
}

mkdir -p tools/bin
# wibo 1.2.0 with tools/wibo's patches: the guest starts at 53-bit x87
# precision as on Windows (required: func_0201368c matches only with it) and
# the TLS fast path (a fraction of the stock link time under Rosetta). The
# stock release starts at 64-bit, so it is not used. macOS installs the
# blob; other hosts build it with tools/wibo/build.sh (git, cmake, ninja, a
# C++ compiler). A wibo without the precision patch is replaced.
if [ -x tools/bin/wibo ] && ! LC_ALL=C grep -a -q WIBO_X87_PRECISION tools/bin/wibo; then
  echo "tools/bin/wibo lacks the x87 precision patch; replacing it (old one kept as tools/bin/wibo.old)"
  mv tools/bin/wibo tools/bin/wibo.old
fi
if [ ! -x tools/bin/wibo ]; then
  if [ "$WIBO" = wibo-macos ] && [ -f "blobs/wibo-macos-$WIBO_VER-tlsfast-x87.xz" ]; then
    xz -dc "blobs/wibo-macos-$WIBO_VER-tlsfast-x87.xz" >tools/bin/wibo
    chmod +x tools/bin/wibo
  else
    sh tools/wibo/build.sh tools/bin/wibo
  fi
fi
fetch "https://github.com/AetiasHax/ds-decomp/releases/download/$DSD_VER/$DSD" tools/bin/dsd
fetch "https://github.com/encounter/objdiff/releases/download/$OBJDIFF_VER/$OBJDIFF" tools/bin/objdiff-cli

if [ ! -f tools/bin/mwccarm/2.0/sp1p5/mwccarm.exe ]; then
  if [ -n "$FFTA2_MWCC" ]; then
    mkdir -p tools/bin/mwccarm/2.0
    cp -R "$FFTA2_MWCC" tools/bin/mwccarm/2.0/sp1p5
  elif [ -f blobs/mwccarm-2.0-sp1p5.tar.xz ]; then
    tar -C tools/bin -xJf blobs/mwccarm-2.0-sp1p5.tar.xz
  else
    echo "missing tools/bin/mwccarm/2.0/sp1p5 (set FFTA2_MWCC)" >&2; exit 1
  fi
fi
# Other versions named in tools/compiler_overrides.txt (e.g. 2.0/sp1p6).
for v in $(sed 's/#.*//' tools/compiler_overrides.txt | awk 'NF == 2 {print $2}' | sort -u); do
  blob=blobs/mwccarm-$(echo "$v" | tr / -).tar.xz
  if [ ! -f "tools/bin/mwccarm/$v/mwccarm.exe" ] && [ -f "$blob" ]; then
    tar -C tools/bin -xJf "$blob"
  fi
  [ -f "tools/bin/mwccarm/$v/mwccarm.exe" ] || { echo "missing tools/bin/mwccarm/$v" >&2; exit 1; }
done

if [ ! -e baserom.nds ]; then
  if [ -n "$FFTA2_ROM" ]; then
    ln -s "$FFTA2_ROM" baserom.nds
  elif [ -f blobs/baserom.nds.xz ]; then
    xz -dc blobs/baserom.nds.xz > baserom.nds
  else
    echo "missing baserom.nds (set FFTA2_ROM)" >&2; exit 1
  fi
fi
python3 - "$ROM_SHA1" <<'EOF'
import hashlib, sys
h = hashlib.sha1(open("baserom.nds", "rb").read()).hexdigest()
if h != sys.argv[1]:
    sys.exit(f"baserom.nds SHA-1 {h} != {sys.argv[1]}")
EOF

if [ ! -d extern/decomp-permuter ]; then
  mkdir -p extern
  git clone -q https://github.com/simonlindholm/decomp-permuter.git extern/decomp-permuter
  git -C extern/decomp-permuter checkout -q "$PERMUTER_REV"
fi
if [ ! -x extern/decomp-permuter/.venv/bin/python ]; then
  python3 -m venv extern/decomp-permuter/.venv
  extern/decomp-permuter/.venv/bin/pip install -q toml Levenshtein
fi

for t in ninja arm-none-eabi-as arm-none-eabi-objdump; do
  command -v "$t" >/dev/null || { echo "missing $t on PATH" >&2; exit 1; }
done

python3 tools/configure.py
ninja
