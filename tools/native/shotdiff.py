"""Compare two screenshots pixel by pixel (the native build's --shot against
the headless player's, both 256x384 RGB PNGs, top screen above bottom).

    python3 tools/native/shotdiff.py A.png B.png [--out DIFF.png] [--tolerance N]

Prints, per screen, how many pixels differ by more than N (default 0) in
any channel and the largest difference. With --radius, look for a color
match within that many pixels in either direction on the same screen.
--allow-pixels gives a per-screen budget for pixels without a match.
--out marks differing pixels red. Stdlib only.
"""
import argparse
import struct
import sys
import zlib


def read_png(path):
    data = open(path, "rb").read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        sys.exit("%s: not a PNG" % path)
    pos, idat, w = 8, b"", 0
    while pos < len(data):
        n, kind = struct.unpack(">I4s", data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        if kind == b"IHDR":
            w, h, depth, ctype = struct.unpack(">IIBB", body[:10])
            if depth != 8 or ctype not in (2, 6):
                sys.exit("%s: only 8-bit RGB/RGBA PNGs" % path)
            bpp = 3 if ctype == 2 else 4
        elif kind == b"IDAT":
            idat += body
        pos += 12 + n
    raw = zlib.decompress(idat)
    stride = w * bpp
    rows, prev = [], bytearray(stride)
    for y in range(h):
        f = raw[y * (stride + 1)]
        line = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if f == 1:
                line[i] = (line[i] + a) & 255
            elif f == 2:
                line[i] = (line[i] + b) & 255
            elif f == 3:
                line[i] = (line[i] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(bytes(line))
        prev = line
    px = [[tuple(r[x * bpp:x * bpp + 3]) for x in range(w)] for r in rows]
    return w, h, px


def write_png(path, w, h, px):
    raw = b"".join(b"\0" + bytes(c for p in row for c in p) for row in px)

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


def pixel_diff(a, b):
    return max(abs(i - j) for i, j in zip(a, b))


def screen_diff(source, target, y0, y1, tolerance, radius):
    """Unmatched source coordinates and the peak same-coordinate difference."""
    width = len(source[0])
    missed = set()
    worst = 0
    for y in range(y0, y1):
        for x, pixel in enumerate(source[y]):
            d = pixel_diff(pixel, target[y][x])
            worst = max(worst, d)
            if d <= tolerance:
                continue
            if radius and any(
                pixel_diff(pixel, target[row][col]) <= tolerance
                for row in range(max(y0, y - radius), min(y1, y + radius + 1))
                for col in range(max(0, x - radius), min(width, x + radius + 1))
            ):
                continue
            missed.add((x, y))
    return missed, worst


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--out")
    ap.add_argument("--tolerance", type=int, default=0)
    ap.add_argument("--radius", type=int, default=0)
    ap.add_argument("--allow-pixels", type=int, default=0)
    args = ap.parse_args()
    if min(args.tolerance, args.radius, args.allow_pixels) < 0:
        ap.error("--tolerance, --radius and --allow-pixels must be nonnegative")
    wa, ha, pa = read_png(args.a)
    wb, hb, pb = read_png(args.b)
    if (wa, ha) != (wb, hb):
        sys.exit("sizes differ: %dx%d and %dx%d" % (wa, ha, wb, hb))
    bad = False
    marked = set()
    half = ha // 2
    for screen, (y0, y1) in (("top", (0, half)), ("bottom", (half, ha))):
        forward, worst = screen_diff(pa, pb, y0, y1, args.tolerance, args.radius)
        reverse = screen_diff(pb, pa, y0, y1, args.tolerance, args.radius)[0] if args.radius else forward
        n = max(len(forward), len(reverse))
        print("%-6s %6d of %d pixels differ (largest %d)" % (screen, n, (y1 - y0) * wa, worst))
        bad |= n > args.allow_pixels
        if args.out:
            marked.update(forward | reverse)
    if args.out:
        out = [[(255, 0, 0) if (x, y) in marked else tuple(c // 3 for c in pa[y][x])
                for x in range(wa)] for y in range(ha)]
        write_png(args.out, wa, ha, out)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
