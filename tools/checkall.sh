#!/bin/sh
# Run every whole-ROM data check: the file layer, text, audio, the three
# script VMs, maps, sprites, font, effects, ebn/obn, the
# laws and the doc citations. Needs baserom.nds (and
# clang for the audio crosscheck); about a minute. Run it after a change that
# moves sources the formats docs cite or that touches a decoder.
#
#   sh tools/checkall.sh [PYTHON]       default: python3
#
# Prints one line per check and exits 1 if any check fails.
cd "$(dirname "$0")/.." || exit 1
if [ -f tools/fastpython.sh ]; then . tools/fastpython.sh; fi
py=${1:-python3}
fail=0
check() {
  name=$1
  shift
  out=$("$py" -B "$@" 2>&1)
  rc=$?
  if [ "$rc" = 0 ]; then
    printf 'ok    %-12s %s\n' "$name" "$(printf '%s\n' "$out" | tail -1 | cut -c1-70)"
  else
    printf 'FAIL  %-12s (exit %s)\n' "$name" "$rc"
    printf '%s\n' "$out" | tail -5 | sed 's/^/      /'
    fail=1
  fi
}
check files tools/ffta2fs.py check
check text tools/ffta2text.py stats
if command -v clang >/dev/null 2>&1; then
  check audio tools/ffta2audio.py crosscheck
else
  echo "skip  audio        (no clang for the crosscheck)"
fi
check scriptvm tools/scriptvm.py check
check eventscript tools/eventscript.py check
check scene3denv tools/scene3denv.py check
check maps tools/ffta2map.py check
check sprites tools/ffta2sprite.py check
check font tools/ffta2font.py check
check efx tools/ffta2efx.py check
check obn tools/ffta2obn.py check
check laws tools/laws.py check
check citations tools/citecheck.py
exit $fail
