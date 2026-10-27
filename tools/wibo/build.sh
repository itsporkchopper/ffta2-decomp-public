#!/bin/sh
# Build the wibo this project compiles and links with: wibo 1.2.0 plus
#   x87-precision.patch: starts the guest at 53-bit x87 precision (control
#     word 0x27f), as Windows does; the host default is 64-bit, and mwccarm
#     then lays out some switches differently from the original build
#     (docs/research/mwccarm-x87-precision.md). WIBO_X87_PRECISION=64
#     restores the host precision for experiments.
#   tls-fastpath.patch: serves TlsGetValue/TlsSetValue for slots 0-63
# from the guest TEB (fs:[0xE10]) without leaving 32-bit mode, as Windows
# does. mwldarm calls TlsGetValue constantly; under Rosetta every call into
# wibo's host code is two mode switches (LJMP64/LJMP32), and they were most
# of the link time. Measured on the full link at load ~75 (2026-10-26):
# identical arm9.o and 21 .bin files; 83 s CPU and 265 s wall, against
# 1090 s CPU and 2505 s wall for the stock 1.2.0 release.
#
#   sh tools/wibo/build.sh OUT     clones, patches and builds into a temp
#                                  directory, copies the binary to OUT
#                                  (macOS: release-macos; Linux x86_64:
#                                  release64, untested here)
#
# Needs git, cmake, ninja and clang (macOS: Apple clang, x86_64 target). The
# macOS result is blobs/wibo-macos-1.2.0-tlsfast-x87.xz, which setup.sh installs. Builds
# are not bit-identical (Mach-O UUID, paths); what must not change is the
# compiler's and linker's output, which the SHA-1-gated build checks.
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=$1
[ -n "$out" ] || { echo "usage: sh tools/wibo/build.sh OUT" >&2; exit 2; }
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
git -c advice.detachedHead=false clone -q --depth 1 --branch 1.2.0 https://github.com/decompals/wibo.git "$tmp/wibo"
git -C "$tmp/wibo" apply "$here/tls-fastpath.patch"
git -C "$tmp/wibo" apply "$here/x87-precision.patch"
case $(uname -s) in
  Darwin) preset=release-macos dir=release ;;
  *) preset=release64 dir=release64 ;;
esac
(cd "$tmp/wibo" && cmake --preset "$preset" -DWIBO_ENABLE_WINE_DLLS=NO >/dev/null &&
  ninja -C "build/$dir" wibo >/dev/null)
cp "$tmp/wibo/build/$dir/wibo" "$out"
echo "$out"
