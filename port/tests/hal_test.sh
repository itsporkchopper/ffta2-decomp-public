#!/bin/sh
# HAL test: port/hal's C for the assembly routines on the window against
# hand-computed results (port/tests/hal_test.c).
#   sh port/tests/hal_test.sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
CFLAGS="-target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Iport/host -Iport/compat -Iport/runtime -Iport/hal -Ibuild/native/gen"
clang $CFLAGS -Wl,-dead_strip -o "$out/hal_test" port/tests/hal_test.c \
  port/hal/sdk_mi.c port/hal/sdk_mtx.c port/hal/sdk_misc.c port/hal/softfloat.c port/hal/game_asm.c \
  port/hal/os.c port/hal/task.c port/host/context.c port/host/context_arm64.S \
  port/runtime/window.c port/runtime/diag.c
"$out/hal_test"
"$out/hal_test" --task-lifecycle

python3 - "$out/hal_test" <<'PY'
import subprocess
import sys
from tempfile import TemporaryFile

for option, expected in (
    ("--valid-thread-list", ("thread 0x02000400 state 1", "thread 0x02000600 state 2")),
    ("--broken-thread-link", ("thread 0x02000400 state 1", "thread record unavailable at 0x03000000")),
    ("--cyclic-thread-list", ("thread 0x02000400 state 1", "thread 0x02000600 state 2",
                             "thread list repeats 0x02000400")),
    ("--overlong-thread-list", ("thread list exceeds 64 records at 0x02008400",)),
    ("--unmapped-thread-info", ("thread info unavailable at 0x0211e9c8",)),
    ("--valid-native-frame", ("fixture_thread_entry+", "thread 0x02000600 state 2")),
    ("--unmapped-native-frame", ("native frame unavailable", "thread 0x02000600 state 2")),
    ("--foreign-native-frame", ("native frame unavailable", "thread 0x02000600 state 2")),
    ("--cyclic-native-frame", ("native frame link does not advance", "thread 0x02000600 state 2")),
):
    # Bound both the time and amount captured if a corrupted list loops again.
    with TemporaryFile() as log:
        result = subprocess.run([sys.argv[1], option], stderr=log, timeout=1)
        log.seek(0)
        output = log.read(8192).decode()
    if result.returncode or any(line not in output for line in expected):
        sys.exit(f"Unexpected {option} output (exit {result.returncode})\n{output}")
print("Guest thread and suspended native frame diagnostics passed.")
PY
