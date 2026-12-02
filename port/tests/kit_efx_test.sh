#!/bin/sh
# Check the kit's effect-resource pictures (kit_efx.h) under AddressSanitizer
# against tools/ffta2efx.py. Needs FFTA2_ROM or baserom.nds; without one it
# says so and passes.
#
# The oracle is ffta2efx.py run read-only as a library: efx_refs (the EFX
# files of pc.bin, pc.idx order), candidate_names, EfxFile (chunks, payload
# keys and the payload fields its `payload` parser returns), and
# texture_image (formats 6 and 7, ffta2sprite.texel_rgba). Its colours are
# turned into the kit's conventions before hashing: the 5-bit value of each
# channel (ffta2sprite.bgr555 rounds c * 255 / 31, so round(v * 31 / 255)
# gives c back) widened as port/ui/canvas.c ui_rgb555 (c << 3 | c >> 3), and
# the premultiply (c * a + 127) / 255.
#
# The tool has no decoder for sprite-frame crops, OAM sprites, BG3 screens,
# colour transfers or per-record sprite fields; the glue below decodes
# those itself (ours, written from docs/formats/efx.md and the rules in
# port/kit/kit_efx.h), so for those it checks the C against a second
# implementation of the same rules, not against the tool. The payload
# offsets and sizes come from the tool's parser (its coverage spans).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "no ROM ($rom), skipped"
  echo "kit_efx_test: 0 checks, 0 failures"
  exit 0
fi
py=${PYTHON:-python3}
oracle="$out/kit_efx_oracle.txt"
FFTA2_ROM="$rom" "$py" -B - "$oracle" <<'EOF'
import os, struct, sys, zlib
sys.path.insert(0, "tools")
import ffta2fs, ffta2efx as E

fs = ffta2fs.open_rom(os.environ["FFTA2_ROM"])
KINDS = (E.K_TEXTURE, E.K_SPRITE, E.K_SEQUENCE, E.K_MESH, E.K_COLOR, E.K_OAM, E.K_BG3)


def widen(c5):
    return (c5 << 3) | (c5 >> 3)


def premul(r, g, b, a):
    return bytes(((r * a + 127) // 255, (g * a + 127) // 255, (b * a + 127) // 255, a))


def rgb555(v):
    return widen(v & 31), widen((v >> 5) & 31), widen((v >> 10) & 31)


def kit_texture(d, info):
    """The tool's decode in the kit's conventions: (w, h, rows of RGBA)."""
    im = E.texture_image(d, info)
    if im is None:
        return None
    w, h, rgba = im
    px = bytearray()
    for k in range(w * h):
        r, g, b, a = rgba[4 * k:4 * k + 4]
        px += premul(widen((r * 31 + 127) // 255), widen((g * 31 + 127) // 255), widen((b * 31 + 127) // 255), a)
    return w, h, bytes(px)


def crc(b):
    return zlib.crc32(b) & 0xffffffff


def exponent(n):                              # Efx_GetTextureDimensionExponent.c:6-17
    for e in range(11):
        if n <= 1 << e:
            return e
    return 11


def mirror(c, n):
    m = c % (2 * n)
    return m if m < n else 2 * n - 1 - m


OBJ_W = ((8, 16, 32, 64), (16, 32, 32, 64), (8, 8, 16, 32))
OBJ_H = ((8, 16, 32, 64), (8, 8, 16, 32), (16, 32, 32, 64))

lines = []
w = lines.append
names = E.candidate_names(fs)
for fi, (r, d) in enumerate(E.efx_refs(fs)):
    e = E.EfxFile(d)
    res = [c for c in e.chunks if c.cls == 0x100 and c.type == E.T_RESOURCE]
    by = dict((k, [c for c in res if c.kind == k]) for k in KINDS)
    nm = names.get(r.id, [])
    w("F %d %s %d %d %d %d %d %s %d" % (fi, r.id, r.slot, -1 if r.sub is None else r.sub, len(d), e.version,
                                        len(e.chunks), " ".join(str(len(by[k])) for k in KINDS), len(nm)))
    for k, p in enumerate(nm):
        w("N %d %d %s" % (fi, k, p))

    def find(kind, number):                   # the last chunk with key (0, kind, number)
        idx = -1
        for k, c in enumerate(by[kind]):
            if c.key[0] == 0 and c.key[2] == number:
                idx = k
        return idx

    texinfo = [c.info for c in by[E.K_TEXTURE]]
    teximg = {}

    def tex_image(k):
        if k not in teximg:
            teximg[k] = kit_texture(d, texinfo[k])
        return teximg[k]

    for kind in KINDS:
        for i, c in enumerate(by[kind]):
            q = c.offset + 16
            w("P %d %d %d %d %d %d %d %d" % (fi, kind, i, c.key[0], c.key[2], c.offset, q, c.offset + c.length))
            if kind == E.K_TEXTURE:
                t = c.info
                if t["format"] == 0xff:
                    w("T %d %d %d 255" % (fi, i, c.key[2]))
                    continue
                im = tex_image(i)
                w("T %d %d %d %d %d %d %d %d %d %d %d %d %s" % (
                    fi, i, c.key[2], t["format"], E.TEX_GX.get(t["format"], 0), t["w"], t["h"], d[q + 2],
                    t["palette"][0], t["palette"][1], t["texels"][0], t["texels"][1],
                    "%d %d %u" % (im[0], im[1], crc(im[2])) if im else "-"))
            elif kind == E.K_SPRITE:
                s = c.info
                w("S %d %d %d %d %d %d %d %s" % (fi, i, c.key[2], len(s["records"]), len(s["textures"]), s["logical"],
                                                s["byte3"], " ".join(str(x) for x in s["textures"])))
                for ri, (fl, ti) in enumerate(s["records"]):
                    a = q + 8 + 0x70 * ri
                    xyz = [struct.unpack_from("<3i", d, a + 16 * v) for v in range(4)]
                    uv = struct.unpack_from("<8i", d, a + 0x40)
                    rgba = struct.unpack_from("<I", d, a + 0x60)[0]
                    tk = find(E.K_TEXTURE, s["textures"][ti]) if ti < len(s["textures"]) else -1
                    if tk >= 0 and texinfo[tk]["format"] == 0xff:
                        tk = -1
                    src, img = (0, 0, 0, 0), "-"
                    if tk >= 0:
                        tw, th = texinfo[tk]["w"], texinfo[tk]["h"]
                        ew, eh = exponent(tw), exponent(th)
                        su = [(uv[2 * v] << ew) >> 8 for v in range(4)]
                        sv = [(uv[2 * v + 1] << eh) >> 8 for v in range(4)]
                        x0, x1 = min(su) // 16, -(-max(su) // 16)
                        y0, y1 = min(sv) // 16, -(-max(sv) // 16)
                        src = (x0, y0, x1 - x0, y1 - y0)
                        im = tex_image(tk)
                        if (im and 1 <= src[2] <= 2048 and 1 <= src[3] <= 2048 and not tw & (tw - 1)
                                and not th & (th - 1)):
                            px = im[2]
                            out = bytearray()
                            for y in range(src[3]):
                                ty = mirror(y0 + y, th)
                                for x in range(src[2]):
                                    o = 4 * (ty * tw + mirror(x0 + x, tw))
                                    out += px[o:o + 4]
                            img = "%u" % crc(bytes(out))
                    w("R %d %d %d %d %d %s %s %u %d %d %d %d %d %s" % (
                        fi, i, ri, fl, ti, " ".join("%d %d %d" % v for v in xyz), " ".join(str(x) for x in uv), rgba,
                        tk, src[0], src[1], src[2], src[3], img))
                firsts = [k for k, (fl, _) in enumerate(s["records"]) if fl & 1]
                for f, r0 in enumerate(firsts):
                    last = r0
                    while (not s["records"][last][0] & 2 and last + 1 < len(s["records"])
                           and not s["records"][last + 1][0] & 1):
                        last += 1
                    w("L %d %d %d %d %d" % (fi, i, f, r0, last - r0 + 1))
            elif kind == E.K_COLOR:
                a, b, n = struct.unpack_from("<HBI", d, q)
                w("C %d %d %d %d %d %d %d" % (fi, i, c.key[2], a, b, q + 7, n))
            elif kind == E.K_OAM:
                info = c.info
                cur = q + 1
                frames = []
                for f in range(d[q]):
                    n = d[cur]
                    frames.append([d[cur + 1 + 20 * k:cur + 21 + 20 * k] for k in range(n)])
                    cur += 1 + 20 * n
                g = struct.unpack_from("<I", d, cur)[0]
                gfx = d[cur + 4:cur + 4 + g]
                # the colour transfer an element record of kind 0xd pairs with it
                col = -1
                for ch in e.chunks:
                    if ch.cls == 0x100 and ch.type == E.T_ELEMENT and d[ch.offset + 14] == 0xd:
                        rec = ch.offset + 16
                        if d[rec + 0x151] == c.key[2] and d[rec + 0x150]:
                            col = find(E.K_COLOR, d[rec + 0x150])
                            break
                w("O %d %d %d %d %d %d %d %d" % (fi, i, c.key[2], info["frames"], info["parts"], cur + 4, g, col))
                cc = by[E.K_COLOR][col] if col >= 0 else None
                pal = []
                if cc is not None:
                    cq = cc.offset + 16
                    n = struct.unpack_from("<I", d, cq + 3)[0]
                    pal = [rgb555(struct.unpack_from("<H", d, cq + 7 + 2 * k)[0]) for k in range(min(256, n // 2))]
                for f, parts in enumerate(frames):
                    ps = []
                    for k, p in enumerate(parts):
                        x, y = struct.unpack_from("<hh", p, 0)
                        shape, size = p[12], p[13]
                        pw = OBJ_W[shape][size] if shape < 3 and size < 4 else 0
                        ph = OBJ_H[shape][size] if shape < 3 and size < 4 else 0
                        tile = struct.unpack_from("<H", p, 16)[0]
                        w("Q %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d" % (
                            fi, i, f, k, x, y, p[4], p[5], p[6], p[7], p[8], p[9], p[11], shape, size, p[15], tile, pw, ph))
                        ps.append((x, y, p[4], p[6], p[7], p[8], p[11], p[15], tile, pw, ph))
                    ok = bool(ps) and cc is not None and all(q_[9] for q_ in ps)
                    shown = [q_ for q_ in ps if not (not q_[2] and q_[5])]
                    ok = ok and bool(shown)
                    if ok:
                        def box(q_):
                            off = (q_[9] // 2, q_[10] // 2) if q_[2] and q_[5] else (0, 0)
                            return q_[0] + off[0], q_[1] + off[1]
                        x0 = min(box(q_)[0] for q_ in shown)
                        y0 = min(box(q_)[1] for q_ in shown)
                        x1 = max(box(q_)[0] + q_[9] for q_ in shown)
                        y1 = max(box(q_)[1] + q_[10] for q_ in shown)
                        W, H = x1 - x0, y1 - y0
                        img = [b"\0\0\0\0"] * (W * H)
                        for q_ in reversed(shown):
                            x, y, aff, hf, vf, dbl, cm, bank, tile, pw, ph = q_
                            bx, by_ = box(q_)
                            bpp = 8 if cm else 4
                            for yy in range(ph):
                                for xx in range(pw):
                                    u = pw - 1 - xx if (not aff and hf) else xx
                                    v = ph - 1 - yy if (not aff and vf) else yy
                                    t = (v // 8) * (pw // 8) + u // 8
                                    if bpp == 4:
                                        off = 32 * (tile + t) + (v & 7) * 4 + (u & 7) // 2
                                    else:
                                        off = 32 * (tile + 2 * t) + (v & 7) * 8 + (u & 7)
                                    if off >= len(gfx):
                                        ok = False
                                        break
                                    ci = (gfx[off] >> (4 * (u & 1))) & 15 if bpp == 4 else gfx[off]
                                    if ci == 0:
                                        continue
                                    if bpp == 4:
                                        ci += 16 * bank
                                    if ci >= len(pal):
                                        ok = False
                                        break
                                    img[(by_ - y0 + yy) * W + (bx - x0 + xx)] = premul(*(pal[ci] + (255,)))
                                if not ok:
                                    break
                            if not ok:
                                break
                    w("OI %d %d %d %s" % (fi, i, f, "%d %d %d %d %u" % (W, H, -x0, -y0, crc(b"".join(img))) if ok else "-"))
            elif kind == E.K_BG3:
                b = c.info
                pal = q + 14 if b["format"] == 8 else 0
                data = q + 14 + (0x200 if b["format"] == 8 else 0)
                img = "-"
                if b["format"] == 8 and (b["w"], b["h"]) in ((128, 128), (256, 256)) and b["bytes"] >= b["w"] * b["h"]:
                    cols = [premul(*(rgb555(struct.unpack_from("<H", d, pal + 2 * k)[0]) + (255,))) for k in range(256)]
                    px = d[data:data + b["w"] * b["h"]]
                    img = "%u" % crc(b"".join(cols[v] if v else b"\0\0\0\0" for v in px))
                w("B %d %d %d %d %d %d %d %d %d %d %s" % (fi, i, c.key[2], b["w"], b["h"], b["format"], pal,
                                                         0x200 if b["format"] == 8 else 0, data, b["bytes"], img))
with open(sys.argv[1], "w") as fh:
    fh.write("\n".join(lines) + "\n")
EOF
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_efx_test" port/tests/kit_efx_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
"$out/kit_efx_test" "$rom" build/native/kit "$oracle"
