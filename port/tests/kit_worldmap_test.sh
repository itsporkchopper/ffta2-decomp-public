#!/bin/sh
# Check the kit's world map data files (kit_worldmap.h) under
# AddressSanitizer against an independent Python decode. Needs FFTA2_ROM or
# baserom.nds; without one it says so and passes.
#
# The oracle reads the files' bytes with tools/ffta2fs.py (run read-only as
# a library) and decodes them below on its own: the area lookup maps (the
# header, both id tables, and the CRC-32 of the area id of every map pixel,
# as GetAreaAt computes it), the route graphs (counts, nodes, edges, route
# points), and samples of the game's cubic spline along every edge in both
# directions, each float operation rounded to single precision as the
# game's float arithmetic is (this checks the kit's port of the two source
# functions, not the running game's soft-float routines). It shares the
# kit's reading of the layout
# (both follow the same game functions), so the C side adds checks of the
# reading itself: World.bin node a - 1 lies in area a of world_mini.bin,
# every edge's first and last route points are its nodes, the edges use
# exactly the route points the file holds.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "no ROM ($rom), skipped"
  echo "kit_worldmap_test: 0 checks, 0 failures"
  exit 0
fi
py=${PYTHON:-/usr/bin/python3}
oracle="$out/kit_worldmap_oracle.tsv"
FFTA2_ROM="$rom" "$py" -B - "$oracle" <<'EOF'
import math, os, struct, sys, zlib
sys.path.insert(0, "tools")
import ffta2fs

fs = ffta2fs.open_rom(os.environ["FFTA2_ROM"])

LOOKUPS = ["worldmap/world_mini.bin", "worldmap/mini_world_mini.bin"]
NAMES = ("NONE TARGO KAMOA BATISTO BISGA GRASS ALDANA SEDRY GARELIA MORLABELLA FROGIS TRAMEDINO NAZAN AISEN "
         "SANDALSA LUPI DELGANTUA GOGUE CUSILI NEZLO ZELEIA").split()
GRAPHS = [(-1, "worldmap/World.bin"), (-2, "worldmap/ship_line.bin")] + [
    (a, "worldmap/AREA_%02d_%s.bin" % (a, NAMES[a])) for a in range(1, 21)]


def f(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def fbits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def area_at(d, x, y):
    w, h, split = struct.unpack_from("<hhh", d, 0)
    if x < 0 or y < 0 or x >= w * 2 or y >= h * 2:
        return 0
    x //= 2
    y //= 2
    ids = d[8:24] if split > x else d[24:40]
    v = d[40 + (y * w) // 2 + x // 2]
    if x & 1:
        v >>= 4
    return ids[v & 15]


def spline(v):
    n = len(v)
    last = n - 1
    c0 = [f(float(x)) for x in v]
    c1 = [0.0] * n
    c2 = [0.0] * n
    c3 = [0.0] * n
    for i in range(1, last):
        c2[i] = f(3.0 * f(c0[i + 1] + f(c0[i - 1] - f(2.0 * c0[i]))))
    w = [0.0] * n
    for i in range(1, last):
        div = f(4.0 - w[i - 1])
        c2[i] = f(f(c2[i] - c2[i - 1]) / div)
        w[i] = f(1.0 / div)
    for i in range(last - 1, 0, -1):
        c2[i] = f(c2[i] - f(c2[i + 1] * w[i]))
    for i in range(last):
        c3[i] = f(f(c2[i + 1] - c2[i]) / 3.0)
        c1[i] = f(f(f(c0[i + 1] - c0[i]) - c2[i]) - c3[i])
    return c0, c1, c2, c3


def evaluate(c, u):
    c0, c1, c2, c3 = c
    m = len(c0) - 1
    i = int(math.floor(u))
    if i < 0:
        i = 0
    elif i >= m:
        i = m - 1
    t = f(u - f(float(i)))
    return f(c0[i] + f(t * f(c1[i] + f(t * f(c2[i] + f(t * c3[i]))))))


with open(sys.argv[1], "w") as fh:
    for k, path in enumerate(LOOKUPS):
        d = fs.read(path)
        w, h, split = struct.unpack_from("<hhh", d, 0)
        grid = bytes(area_at(d, x, y) for y in range(2 * h) for x in range(2 * w))
        cells = ((h - 1) * w) // 2 + (w - 1) // 2 + 1
        fh.write("L %d %d %d %d %d %d %d %s %s %u\n" % (
            k, len(d), w, h, split, cells, zlib.crc32(d) & 0xffffffff,
            ",".join(str(b) for b in d[8:24]), ",".join(str(b) for b in d[24:40]),
            zlib.crc32(grid) & 0xffffffff))
    for g, path in GRAPHS:
        d = fs.read(path)
        n, e = struct.unpack_from("<ii", d, 0)
        eo = 8 + 4 * n
        po = eo + 8 * e
        pts = (len(d) - po) // 4
        edges = [struct.unpack_from("<hhhh", d, eo + 8 * i) for i in range(e)]
        used = max([ed[3] for ed in edges] + [-1]) + 1
        fh.write("G %d %d %d %d %d %d %u %s\n" % (g, n, e, pts, len(d), used, zlib.crc32(d) & 0xffffffff, path))
        for i in range(n):
            fh.write("N %d %d %d %d\n" % ((g, i) + struct.unpack_from("<hh", d, 8 + 4 * i)))
        for i in range(pts):
            fh.write("P %d %d %d %d\n" % ((g, i) + struct.unpack_from("<hh", d, po + 4 * i)))
        for i, (a, b, first, last) in enumerate(edges):
            fh.write("E %d %d %d %d %d %d\n" % (g, i, a, b, first, last))
            for rev in (0, 1):
                idx = list(range(first, last + 1))
                if rev:
                    idx.reverse()
                p = [struct.unpack_from("<hh", d, po + 4 * j) for j in idx]
                cx = spline([q[0] for q in p])
                cy = spline([q[1] for q in p])
                span = (len(p) - 1) * 240
                # the game's steps k / 240 (and two past each end)
                for k in list(range(0, span + 1, 7)) + [span, -120, span + 120]:
                    u = f(f(float(k)) / 240.0)
                    fh.write("S %d %d %d %d %08x %08x\n" % (g, i, rev, k, fbits(evaluate(cx, u)), fbits(evaluate(cy, u))))
EOF
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_worldmap_test" port/tests/kit_worldmap_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
"$out/kit_worldmap_test" "$rom" build/native/kit "$oracle"
