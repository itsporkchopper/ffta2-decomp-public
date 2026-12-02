#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -std=gnu11 -O1 -Wall -DFFTA2_BUILD_FAST_TEXT=1 -Iport/runtime -Iport/host -Iport/compat \
  -Ibuild/native/gen $(pkg-config --cflags sdl3) -o "$out/gameplay_settings_test" \
  port/tests/gameplay_settings_test.c port/runtime/gameplay_options.c port/host/launcher_sdl.c \
  port/runtime/file_store.c -framework CoreFoundation $(pkg-config --libs sdl3)
"$out/gameplay_settings_test"
"$out/gameplay_settings_test" '<plist><dict><key>Incomplete'
"$out/gameplay_settings_test" '<plist version="1.0"><array><string>Keep this</string></array></plist>'
"$out/gameplay_settings_test" --fifo
"$out/gameplay_settings_test" --retry
"$out/gameplay_settings_test" --busy
