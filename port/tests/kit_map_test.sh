#!/bin/sh
# Check the kit's battle map textures (kit_map.h) under AddressSanitizer
# against tools/ffta2map.py. Needs FFTA2_ROM or baserom.nds; without one it
# says so and passes.
#
# The oracle is ffta2map.py run read-only as a library: Maps, MapFile and
# texel_rgba decode, ffta2png.palette reads the colours. The glue below
# only lists what they return and hashes each texture after two kit
# conventions the tool does not share: channel widening as port/ui/canvas.c
# ui_rgb555 (c << 3 | c >> 3, where ffta2png widens c << 3 | c >> 2; the
# 5-bit value is c >> 3 of either) and the premultiply (c * a + 127) / 255.
# Per TEX descriptor it also lists the PLTT descriptors its quads name
# (MapFile.quads) and those the game binds to it (MapFile.drawn_descriptors).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "no ROM ($rom), skipped"
  echo "kit_map_test: 0 checks, 0 failures"
  exit 0
fi
py=${PYTHON:-python3}
oracle="$out/kit_map_oracle.tsv"
FFTA2_ROM="$rom" "$py" -B - "$oracle" <<'EOF'
import os, sys, zlib
sys.path.insert(0, "tools")
import ffta2map, ffta2png

M = ffta2map.Maps(ffta2map.fs(os.environ["FFTA2_ROM"]))


def widen(c):
    v = c >> 3
    return (v << 3) | (v >> 3)


with open(sys.argv[1], "w") as fh:
    for i in range(M.count()):
        r = M.ctrl.records[i]
        m = M.map(i)
        tex = M.texture(i)
        pals = M.palettes(i)
        drawn = m.drawn_descriptors()
        fh.write("R %d %d %d %d %d %d %d %d %d %d %d\n" % (
            i, r["map_id"], r["texture_entries"], r["palette_entries"], r["texture_bytes"], r["palette_bytes"],
            M.ctrl.texture_index(i), M.ctrl.palette_index(i, 0), len(m.texdesc), len(m.paldesc), len(pals)))
        for p, d in enumerate(m.paldesc):
            fh.write("P %d %d %d %d\n" % (i, p, d["format"], d["offset"]))
        for t, d in enumerate(m.texdesc):
            own = next((q["pal"] for q in m.quads if q["tex"] == t), -1)
            named = len(set(q["pal"] for q in m.quads if q["tex"] == t))
            bound = sorted(set(pd for td, pd in drawn.values() if td == t))
            fh.write("T %d %d %d %d %d %d %d %d %d %d\n" % (i, t, d["width"], d["height"], d["format"], d["offset"], own,
                                                            named, len(bound), bound[0] if bound else -1))
            if own < 0:
                continue
            pd = m.paldesc[own]
            width = d["width"]
            rows = len(tex) // width
            for v, data in enumerate(pals):
                pal = ffta2png.palette(data, pd["offset"], ffta2map.PALETTE_COLORS.get(pd["format"], 256))
                lut = []
                for b in range(256):
                    cr, cg, cb, ca = ffta2map.texel_rgba(d["format"], b, pal)
                    cr, cg, cb = widen(cr), widen(cg), widen(cb)
                    lut.append(bytes(((cr * ca + 127) // 255, (cg * ca + 127) // 255, (cb * ca + 127) // 255, ca)))
                img = b"".join(lut[x] for x in tex[d["offset"]:d["offset"] + rows * width])
                fh.write("I %d %d %d %d %d %u\n" % (i, t, v, width, rows, zlib.crc32(img) & 0xffffffff))
EOF
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_map_test" port/tests/kit_map_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
"$out/kit_map_test" "$rom" build/native/kit "$oracle"
