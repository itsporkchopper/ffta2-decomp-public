#!/bin/sh
# Check the kit's quest, rumour and notice text (kit_event_text.h,
# kit_book_*) under AddressSanitizer against tools/ffta2text.py. Needs
# FFTA2_ROM or baserom.nds; without one it says so and passes.
#
# The oracle is ffta2fs.py and ffta2text.parse_table run read-only as
# libraries: for each book and language the entry count, each entry's
# message count, and each message's length and the CRC-32 of its bytes. No
# text is written.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "no ROM ($rom), skipped"
  echo "kit_book_text_test: 0 checks, 0 failures"
  exit 0
fi
py=${PYTHON:-python3}
oracle="$out/kit_book_text_oracle.tsv"
FFTA2_ROM="$rom" "$py" -B - "$oracle" <<'EOF'
import os, sys, zlib
sys.path.insert(0, "tools")
import ffta2fs, ffta2text

f = ffta2fs.open_rom(os.environ["FFTA2_ROM"])
with open(sys.argv[1], "w") as fh:
    for book, name in enumerate(("JH_questtext", "JH_uwasatext", "JH_freepapermes")):
        for lang in range(4):
            pak = f.pak("system/rom/%s_rom_%d.idx" % (name, lang), "system/rom/%s_%d.pak" % (name, lang))
            fh.write("N %d %d %d\n" % (book, lang, pak.count()))
            for c in range(pak.count()):
                e = pak.entry(c)
                data = pak.read(c) if e.type == 0 else b""
                recs = ffta2text.parse_table(data, 2) if len(data) >= 4 else []
                fh.write("E %d %d %d %d %d %d\n" % (book, lang, c, e.type, len(data), len(recs)))
                for r in recs:
                    fh.write("M %d %d %d %d %d %u\n" % (book, lang, c, r.index, r.length, zlib.crc32(r.raw) & 0xffffffff))
EOF
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_book_text_test" port/tests/kit_book_text_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
"$out/kit_book_text_test" "$rom" "$oracle"
