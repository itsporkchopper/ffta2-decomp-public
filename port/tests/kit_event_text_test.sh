#!/bin/sh
# Check the kit's event message text (kit_event_text.h) under
# AddressSanitizer against tools/ffta2text.py. Needs FFTA2_ROM or
# baserom.nds; without one it says so and passes.
#
# The oracle is ffta2fs.py (the paks) and ffta2text.py (parse_table,
# decode) run read-only as libraries; the glue below lists, for all four
# languages, each file's entry type and message count and each message's
# byte length, the CRC-32 of its bytes and the number of page-end tags
# ({end}, control code 1) in ffta2text's decoding. No text is written.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "no ROM ($rom), skipped"
  echo "kit_event_text_test: 0 checks, 0 failures"
  exit 0
fi
py=${PYTHON:-python3}
oracle="$out/kit_event_text_oracle.tsv"
FFTA2_ROM="$rom" "$py" -B - "$oracle" <<'EOF'
import os, re, sys, zlib
sys.path.insert(0, "tools")
import ffta2fs, ffta2text

f = ffta2fs.open_rom(os.environ["FFTA2_ROM"])
cs = ffta2text.rom_charset(f)
end = re.compile(r"\{end(?::\d+)?\}")
with open(sys.argv[1], "w") as fh:
    for lang in range(4):
        pak = f.pak("event/rom/ev_msg%d_rom.idx" % lang, "event/rom/ev_msg%d.pak" % lang)
        fh.write("N %d %d\n" % (lang, pak.count()))
        for c in range(pak.count()):
            e = pak.entry(c)
            if e.type != 0:
                fh.write("F %d %d %d 0\n" % (lang, c, e.type))
                continue
            data = pak.read(c)
            recs = ffta2text.parse_table(data, 0) if len(data) >= 2 else []
            fh.write("F %d %d 0 %d\n" % (lang, c, len(recs)))
            for r in recs:
                text, _ = ffta2text.decode(r.raw, cs)
                fh.write("M %d %d %d %d %u %d\n" % (lang, c, r.index, r.length, zlib.crc32(r.raw) & 0xffffffff,
                                                    len(end.findall(text))))
EOF
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_event_text_test" port/tests/kit_event_text_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
"$out/kit_event_text_test" "$rom" build/native/kit "$oracle"
