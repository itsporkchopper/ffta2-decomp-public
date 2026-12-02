#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
pkg-config --cflags sdl3 > "$out/replay-script-cflags.rsp"
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -Wl,-dead_strip \
  -Iport/runtime -Iport/compat -Iport/hal -Iport/host -Iport/sound -Iport/ui -Ibuild/native/gen \
  "@$out/replay-script-cflags.rsp" -o "$out/replay_script_test" \
  port/tests/replay_script_test.c port/runtime/file_store.c -lz
result=$("$out/replay_script_test")
case "$result" in
  "dump 02000400 3 aabbcc fixture/registers
dump 04000000 3 aabbcc fixture/mmio"*) printf '%s\n' "$result" ;;
  *) printf 'Unexpected replay dump output\n%s\n' "$result" >&2; exit 1 ;;
esac
for line in '2 unknown 1' '2 keys garbage' '2 keys 1junk' '2 keys -1' \
  '2 vblank 4294967296' '2 sndstatus 1 2' '2 touch 12' '2 touch 256 0' \
  '2 touch - extra' '2 dump 2000400 1 name extra' '2 dump ffffffff 2 overflow' \
  '2 dump 10000000 1 unmapped' '2 dump 4001fff 2 register_boundary' \
  '2 write 100000000 12' '2 write 4000000 12z3' '2 write 10000000 12' \
  '2 write 4ffffff abcd' '2 shot' '2'; do
  status=0
  result=$("$out/replay_script_test" "$line" 2>&1) || status=$?
  if [ "$status" -ne 2 ]; then
    printf 'Expected replay to reject "%s", got status %s\n' "$line" "$status" >&2
    exit 1
  fi
  case "$result" in
    *"Invalid replay command on line 1"*) ;;
    *) printf '%s\n' "$result" >&2; exit 1 ;;
  esac
done
status=0
script=$(printf '1 keys 1\n\n3 touch - extra')
result=$("$out/replay_script_test" "$script" 2>&1) || status=$?
[ "$status" -eq 2 ]
case "$result" in
  "Invalid replay command on line 3"*) ;;
  *) printf '%s\n' "$result" >&2; exit 1 ;;
esac

status=0
result=$("$out/replay_script_test" --watchdog '1 02000400:3 10000000:1 04000000:2' 2>&1) || status=$?
if [ "$status" -ne 4 ]; then
  printf 'Expected a watchdog timeout, got status %s\n%s\n' "$status" "$result" >&2
  exit 1
fi
case "$result" in
  *"watchdog: frame 12"*"thread state unavailable during startup"*"02000400: aabbcc"*"Cannot dump 1 bytes at 10000000"*"04000000: dead"*) ;;
  *) printf 'Unexpected watchdog diagnostics\n%s\n' "$result" >&2; exit 1 ;;
esac

status=0
result=$("$out/replay_script_test" --watchdog-live "$(printf '1\t02000400:0x3\t')" 2>&1) || status=$?
[ "$status" -eq 4 ]
case "$result" in
  *"watchdog: frame 12"*"fixture threads"*"02000400: aabbcc"*) ;;
  *) printf 'Unexpected watchdog diagnostics\n%s\n' "$result" >&2; exit 1 ;;
esac
for options in '-1' '4294967296' '1junk' '1 02000400' '1 ffffffff:2' '1 02000400:3@4'; do
  status=0
  result=$("$out/replay_script_test" --watchdog "$options" 2>&1) || status=$?
  [ "$status" -eq 2 ]
  case "$result" in
    "FFTA2_WATCHDOG expects SECONDS"*) ;;
    *) printf 'Unexpected watchdog configuration error\n%s\n' "$result" >&2; exit 1 ;;
  esac
done
