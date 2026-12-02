#!/usr/bin/env python3
"""Expected results for the kit's sub-screen menu graphics (port/kit/kit_nc.c).
port/tests/kit_nc_test.sh runs it.

    python3 tools/native/kit_nc_oracle.py ROM OUT/

Writes OUT/nc.txt (game-derived numbers and SHA-1s only; keep it under
build/), one case per line:

  kind E KIND                     reader of nc entry E (palette, character,
                                  tilemap, sprite)
  pal L E COUNT SHA1 SHA1         palette: colour count, SHA-1 of the RGBA
                                  colours, SHA-1 of the stored BGR555
  chr L E SIZE SHA1               character bytes
  map L E COUNT SHA1              tilemap entries (stored bytes)
  spr L E LISTS TEXELS BPP PAL    sprite entry: lists, texel bytes, the
                                  bits per pixel and OBJ palette it is drawn
                                  with
  list L E LIST PARTS W H OX OY SHA1   kit_nc_sprite(E, LIST, -1): image size,
                                  origin and SHA-1 of the RGBA, or "- -" sizes
                                  for an empty list
  part L E LIST I x y affine unk05 hflip vflip double unk09 colorMode shape
       size palette tile w h b10 b14 b18 b19   every field of the record
  layer L S N BG CHR MAP PAL BPP BASE PRIO SHA1   scene S layer N and
                                  kit_nc_background's image of it
  scene L S W H SHA1 NAME         kit_nc_scene(S)
  subres L SECTION COUNT V...     SubResPos.bin sections as s16
  key E CH K TICK VALUE           icon_anim keyframes
  curve E CH TICK VALUE           kit_curve_eval samples
  job L JOB SHA1                  kit_nc_job_label(JOB)

L is the language index (0 us, 1 de, 2 es, 3 fr). Images are RGBA8 bytes R,
G, B, A, premultiplied (here every pixel is opaque or fully transparent),
colours as port/ui/canvas.c ui_rgb555 (c << 3 | c >> 3).

The decoders here are written from the game code (citations inline), not
from port/kit/kit_nc.c. The entry kinds are also checked against the one
layout whose sizes add up (ffta2sprite.NcEntry), and the formats against
the header words no code reads (width, height, bpp): corroboration from
the data that a shared misreading would not survive.
"""

import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import ffta2fs  # noqa: E402
import ffta2sprite as S  # noqa: E402

LANGS = ("us", "de", "es", "fr")   # Language_GetResourceCode
NC_IDX, NC_PAK = "menu/nc_rom/%s/nc_rom.idx", "menu/nc_rom/%s/nc.pak"   # gMenuNcPakPathFmt
SUBRES = "menu/nc_rom/%s/SubResPos.bin"   # gMenuSubResPosCopyPathFmt
CURVE_IDX, CURVE_PAK = "menu/icon_rom/icon_anim_rom.idx", "menu/icon_rom/icon_anim.pak"
JOB_IDS = 0x0211E894    # gJobLabelIdsByAtlasIndexStorage, zero-terminated (JobLabel_GetAtlasIndex.c:11-16)

P, C, M, SP = "palette", "character", "tilemap", "sprite"
# Reader per entry, from the loaders (each line's caller):
KINDS = {}


def _set(kind, *entries):
    for e in entries:
        KINDS[e] = kind


# MenuGraphicsUnitStripDisplayRuntime.c (unit strip)
_set(P, 0x00, 0x04, 0x07, 0x0a)
_set(C, 0x01)
_set(M, 0x02, 0x03, 0x06, 0x09)
_set(SP, 0x05, 0x08)
# MenuGraphicsSubScreenMenuRuntime.c:155-169 (sub-screen menu)
_set(P, 0x0b, 0x0f)
_set(C, 0x0c)
_set(M, 0x0d, 0x0e)
_set(SP, 0x10)
# MenuGraphicsSubTilemapSceneRuntime.c:261-282 (0x20: no opener; shaped as a tilemap)
_set(P, 0x11, 0x12, 0x23)
_set(C, 0x13, 0x14)
_set(M, 0x15, 0x16, 0x21, 0x22, *range(0x17, 0x21))
_set(SP, 0x24)
# ItemInfoDetailView.c, ItemInfoEquipmentPermissionView.c (item info)
_set(P, 0x25, 0x2a, 0x41)
_set(C, 0x26, 0x40, 0x42)
_set(M, 0x27, 0x28, 0x29, 0x43, 0x44, *range(0x2c, 0x40))
_set(SP, 0x2b)
# ov008/ShopSubDisplayPreview.c (shop preview)
_set(P, 0x45, 0x48)
_set(C, 0x46)
_set(M, 0x47)
_set(SP, 0x49)
# ov010/TitleOverlayRuntime.c (title)
_set(P, 0x4a)
_set(C, 0x4b, 0x4c)
_set(M, 0x4d, 0x4e)
# ov004/ov005 auction, ov006 mini world map
_set(C, 0x4f)
_set(P, 0x50, 0x51, 0x57)
_set(SP, 0x52)
_set(M, 0x53, 0x54, 0x55, 0x56)

# Sprite entries: (bits per pixel of the draw calls' colorMode, OBJ palette
# entry loaded with it). colorMode 1 only at MenuGraphicsSubTilemapSceneRuntime.c:131, :328.
SPRITES = {0x05: (4, 0x04), 0x08: (4, 0x07), 0x10: (4, 0x0f), 0x24: (8, 0x23),
           0x2b: (4, 0x2a), 0x49: (4, 0x48), 0x52: (4, 0x51)}

# Bg_ConfigureSubLayout (GraphicsHeapSubBgCharacterRuntime.c:241-260):
# per mode, per BG: (priority, bpp). BGnCNT bit 7 = 8bpp; bits 0-1 priority.
MODES = {0: ((3, 4), (0, 4), (2, 4), (0, 4)),
         1: ((3, 8), (2, 8), (1, 4), (0, 4)),
         2: ((2, 4), (0, 4), (3, 4), (1, 4)),
         3: ((3, 4), (2, 4), (1, 4), (0, 4)),
         4: ((3, 4), (0, 4), (2, 4), (1, 4)),
         5: ((3, 8), (2, 4), (1, 8), (0, 4))}


def layer(mode, bg, c, m, p):
    prio, bpp = MODES[mode][bg]
    return (bg, c, m, p, bpp, 0, prio)


# Scenes: (name, [(bg, character, tilemap, palette, bpp, tile_base, priority)]).
SCENES = [
    ("unit strip: opening", [layer(0, 0, 0x01, 0x06, 0x00)]),
    ("unit strip", [layer(0, 0, 0x01, 0x02, 0x00)]),
    ("unit strip: mirrored previews", [layer(0, 0, 0x01, 0x09, 0x00)]),
    ("sub tilemap scene: saved variant 0", [layer(1, 0, 0x13, 0x15, 0x11)]),
    ("sub tilemap scene", [layer(1, 0, 0x13, 0x16, 0x11), layer(1, 2, 0x14, 0x21, 0x11),
                           layer(1, 3, 0x14, 0x22, 0x11)]),
]
for _v in range(1, 10):
    SCENES.append(("sub tilemap scene: tier %d" % _v,
                   [layer(1, 0, 0x13, 0x16, 0x11), layer(1, 1, 0x13, 0x16 + _v, 0x11),
                    layer(1, 2, 0x14, 0x21, 0x11), layer(1, 3, 0x14, 0x22, 0x11)]))
SCENES += [
    ("shop preview", [layer(4, 0, 0x46, 0x47, 0x45)]),
    ("title", [layer(5, 0, 0x4b, 0x4d, 0x4a), layer(5, 2, 0x4c, 0x4e, 0x4a)]),
    ("auction", [layer(3, 0, 0x4f, 0x53, 0x50)]),
    ("mini world map", [layer(3, 0, 0x4f, 0x54, 0x50), layer(3, 2, 0x4f, 0x55, 0x50)]),
    ("mini world map: values", [layer(3, 0, 0x4f, 0x54, 0x50), layer(3, 2, 0x4f, 0x56, 0x50)]),
    ("sub screen menu", [layer(2, 0, 0x0c, 0x0d, 0x0b), layer(2, 2, 0x0c, 0x0e, 0x0b)]),
    ("item info: unit", [layer(4, 0, 0x26, 0x27, 0x25), layer(4, 2, 0x26, 0x28, 0x25)]),
    ("item info: item", [layer(4, 0, 0x26, 0x27, 0x25), layer(4, 2, 0x26, 0x29, 0x25)]),
    ("equipment permissions", [layer(4, 0, 0x42, 0x43, 0x41), layer(4, 2, 0x42, 0x44, 0x41)]),
]

JOB_SAMPLES = list(range(256))


def ds_rgb(c):
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    return tuple(v << 3 | v >> 3 for v in (r, g, b))


def sha(b):
    return hashlib.sha1(bytes(b)).hexdigest()


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


# ------------------------------------------------------------ entry readers

def read_palette(d):
    """MenuGraphics_FinishResourceLoad.c:20-24: words at 0 and 4, byte count
    at 8, colours at 12."""
    n = u32(d, 8)
    if 12 + n > len(d):
        raise ValueError("palette past the end")
    cols = struct.unpack_from("<%dH" % (n // 2), d, 12)
    return cols, d[12:12 + n]


def read_block(d):
    """MenuGraphics_FinishCharacterLoad.c:17-28 / FinishTilemapLoad.c:22-33:
    three words, byte count at 12, data at 16."""
    n = u32(d, 12)
    if 16 + n > len(d):
        raise ValueError("block past the end")
    return struct.unpack_from("<3I", d, 0), d[16:16 + n]


def read_sprites(d):
    """MenuGraphics_FinishSpriteLoad.c:29-60: u32 list count; per list 4
    bytes (byte 0 the count) and 20-byte records; u32 word, u32 byte count,
    texels."""
    lists = u32(d, 0)
    q = 4
    out = []
    for _ in range(lists):
        count = d[q]
        q += 4
        parts = []
        for _ in range(count):
            r = d[q:q + 20]
            if len(r) < 20:
                raise ValueError("record past the end")
            x, y = struct.unpack_from("<hh", r, 0)
            parts.append(dict(x=x, y=y, affine=r[4], unk05=r[5], hflip=r[6], vflip=r[7], double=r[8], unk09=r[9],
                              color_mode=r[11], shape=r[12], size=r[13], palette=r[15],
                              tile=struct.unpack_from("<H", r, 16)[0], unread=(r[10], r[14], r[18], r[19])))
            q += 20
        out.append(parts)
    word, n = struct.unpack_from("<II", d, q)
    if q + 8 + n > len(d):
        raise ValueError("texels past the end")
    return out, word, d[q + 8:q + 8 + n]


# DS OBJ sizes by shape (square, wide, tall) and size (GBATEK "OBJ Attribute 0/1").
OBJ_SIZE = [[(8, 8), (16, 16), (32, 32), (64, 64)],
            [(16, 8), (32, 8), (32, 16), (64, 32)],
            [(8, 16), (8, 32), (16, 32), (32, 64)]]


def tile_pixel(texels, unit, bpp, x, y):
    """Pixel X, Y of the 8 x 8 tile at 32-byte unit UNIT; None outside."""
    if bpp == 4:
        o = unit * 32 + y * 4 + x // 2
        if o >= len(texels):
            return None
        return (texels[o] >> (4 * (x & 1))) & 15
    o = unit * 32 + y * 8 + x
    if o >= len(texels):
        return None
    return texels[o]


def render_list(parts, texels, bpp, cols, override=-1):
    """The OAM entries MenuGraphics_DrawSubSprites writes for PARTS
    (SubOamBuffer.c:56-82) as the DS draws them in 1D mapping, 32-byte
    steps (Bg_ConfigureSubLayout sets DISPCNT bit 4 and clears bits 20-21,
    GraphicsHeapSubBgCharacterRuntime.c:229). OAM 0 is in front."""
    if not parts:
        return None
    boxes = []
    for p in parts:
        w, h = OBJ_SIZE[p["shape"]][p["size"]]
        boxes.append((p["x"], p["y"], w, h))
    x0 = min(b[0] for b in boxes)
    y0 = min(b[1] for b in boxes)
    x1 = max(b[0] + b[2] for b in boxes)
    y1 = max(b[1] + b[3] for b in boxes)
    W, H = x1 - x0, y1 - y0
    img = bytearray(W * H * 4)
    step = 1 if bpp == 4 else 2    # an 8bpp tile is two 32-byte units
    for p, (bx, by, w, h) in reversed(list(zip(parts, boxes))):
        bank = p["palette"] if override < 0 else override
        tw = w // 8
        for y in range(h):
            for x in range(w):
                u = x
                v = y
                if not p["affine"]:
                    if p["hflip"]:
                        u = w - 1 - x
                    if p["vflip"]:
                        v = h - 1 - y
                t = (v // 8) * tw + u // 8
                c = tile_pixel(texels, p["tile"] + t * step, bpp, u & 7, v & 7)
                if c is None:
                    raise ValueError("part outside the texels")
                if c == 0:
                    continue
                ci = c + 16 * bank if bpp == 4 else c
                r, g, b = ds_rgb(cols[ci])
                o = ((by - y0 + y) * W + (bx - x0 + x)) * 4
                img[o:o + 4] = bytes((r, g, b, 255))
    return W, H, -x0, -y0, bytes(img)


def render_bg(chars, tmap, cols, bpp, base):
    """A 32 x 32 text BG: entry bits 0-9 tile, 10 flip X, 11 flip Y, 12-15
    palette bank (4bpp); tile t at (t - BASE) tiles into the data; colour 0
    and tiles outside the data transparent."""
    tb = 32 if bpp == 4 else 64
    img = bytearray(256 * 256 * 4)
    ents = struct.unpack_from("<%dH" % (len(tmap) // 2), tmap, 0)
    for i, e in enumerate(ents[:1024]):
        tx, ty = i % 32, i // 32
        t, hf, vf, bank = e & 0x3ff, (e >> 10) & 1, (e >> 11) & 1, e >> 12
        k = t - base
        if k < 0 or (k + 1) * tb > len(chars):
            continue
        for y in range(8):
            for x in range(8):
                u = 7 - x if hf else x
                v = 7 - y if vf else y
                if bpp == 4:
                    c = (chars[k * 32 + v * 4 + u // 2] >> (4 * (u & 1))) & 15
                    ci = c + 16 * bank
                else:
                    c = chars[k * 64 + v * 8 + u]
                    ci = c
                if c == 0:
                    continue
                r, g, b = ds_rgb(cols[ci])
                o = ((ty * 8 + y) * 256 + tx * 8 + x) * 4
                img[o:o + 4] = bytes((r, g, b, 255))
    return bytes(img)


def composite(layers, imgs, backdrop):
    """DS layer order: lower priority value in front, then lower BG."""
    out = bytearray(bytes(ds_rgb(backdrop) + (255,)) * (256 * 256))
    order = sorted(range(len(layers)), key=lambda i: (layers[i][6], layers[i][0]), reverse=True)
    for i in order:
        img = imgs[i]
        for o in range(0, len(img), 4):
            if img[o + 3]:
                out[o:o + 4] = img[o:o + 4]
    return bytes(out)


# ------------------------------------------------------------ curves

def read_curves(d):
    """MenuGraphics_ReadKeyedVisualCurve (UnitActorStatusIconKeyedVisualRuntime.c:644-669):
    u8 count, 3 bytes skipped, then s32 tick (>> 12) and s32 value per key;
    three curves in a row (:673-678)."""
    q = 0
    out = []
    for _ in range(3):
        n = d[q]
        q += 4
        keys = []
        for _ in range(n):
            t, v = struct.unpack_from("<ii", d, q)
            keys.append((t >> 12, v))
            q += 8
        out.append(keys)
    return out


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def s32(v):
    v &= 0xffffffff
    return v - (1 << 32) if v & 0x80000000 else v


def eval_curve(keys, x):
    """Curve_EvaluateChannel (ov000/Curve_EvaluateChannel.c:10-16) with
    Curve_EvaluateTrack (ov000/Curve_EvaluateTrack.c:17-33), no loop."""
    if not keys:
        return 0
    if len(keys) == 1:
        return keys[0][1]
    if x < keys[0][0]:
        return keys[0][1]    # the game reads uninitialised locals; the kit's choice
    py = px = 0
    cy = 0
    for kx, ky in keys:
        cy = ky
        if kx == x:
            return ky
        if kx > x:
            return s32(py + trunc_div(s32((ky - py) * (x - px)), kx - px))
        px, py = kx, ky
    return cy


# ------------------------------------------------------------ main

def main(argv):
    if len(argv) != 3:
        sys.stderr.write(__doc__)
        return 2
    with open(argv[1], "rb") as f:
        fs = ffta2fs.GameFS(f.read())
    out = argv[2]
    if not os.path.isdir(out):
        os.makedirs(out)
    lines = []
    for e in range(0x58):
        lines.append("kind %d %s" % (e, KINDS[e]))
    for li, lang in enumerate(LANGS):
        pak = fs.pak(NC_IDX % lang, NC_PAK % lang)
        assert pak.count() == 0x58
        data = {}
        for e in range(0x58):
            d = pak.read(e)
            data[e] = d
            fit = S.NcEntry(d, pak.entry(e).record.exact_size).kind
            want = {P: "palette", C: "bg", M: "bg", SP: "sprite"}[KINDS[e]]
            if fit != want:
                raise SystemExit("nc %s %d: the code reads it as %s, the sizes fit %s" % (lang, e, KINDS[e], fit))
        pals = {}
        for e in range(0x58):
            d = data[e]
            k = KINDS[e]
            if k == P:
                cols, raw = read_palette(d)
                pals[e] = cols
                rgba = b"".join(bytes(ds_rgb(c) + (255,)) for c in cols)
                lines.append("pal %d %d %d %s %s" % (li, e, len(cols), sha(rgba), sha(raw)))
            elif k == C:
                words, raw = read_block(d)
                lines.append("chr %d %d %d %s" % (li, e, len(raw), sha(raw)))
            elif k == M:
                words, raw = read_block(d)
                lines.append("map %d %d %d %s" % (li, e, len(raw) // 2, sha(raw)))
        for e in sorted(SPRITES):
            lists, word, texels = read_sprites(data[e])
            bpp, pe = SPRITES[e]
            cols = pals[pe]
            lines.append("spr %d %d %d %d %d %d" % (li, e, len(lists), len(texels), bpp, pe))
            for l, parts in enumerate(lists):
                r = render_list(parts, texels, bpp, cols)
                if r is None:
                    lines.append("list %d %d %d 0 - - - - -" % (li, e, l))
                else:
                    W, H, ox, oy, img = r
                    lines.append("list %d %d %d %d %d %d %d %d %s" % (li, e, l, len(parts), W, H, ox, oy, sha(img)))
                for i, p in enumerate(parts):
                    w, h = OBJ_SIZE[p["shape"]][p["size"]] if p["shape"] < 3 else (0, 0)
                    lines.append("part %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d" % (
                        li, e, l, i, p["x"], p["y"], p["affine"], p["unk05"], p["hflip"], p["vflip"], p["double"],
                        p["unk09"], p["color_mode"], p["shape"], p["size"], p["palette"], p["tile"], w, h,
                        p["unread"][0], p["unread"][1], p["unread"][2], p["unread"][3]))
        for s, (name, layers) in enumerate(SCENES):
            imgs = []
            for n, (bg, ce, me, pe, bpp, base, prio) in enumerate(layers):
                cw, chars = read_block(data[ce])
                mw, tmap = read_block(data[me])
                # corroboration from words no code reads: bits per pixel in
                # word 2 of both headers, every tile inside the character set
                tb = 32 if bpp == 4 else 64
                top = max(e & 0x3ff for e in struct.unpack_from("<1024H", tmap, 0))
                if cw[2] != bpp or mw[2] != bpp or top - base >= len(chars) // tb:
                    raise SystemExit("scene %s layer %d: header bpp %d/%d, top tile %d of %d" % (
                        name, n, cw[2], mw[2], top, len(chars) // tb))
                img = render_bg(chars, tmap, pals[pe], bpp, base)
                imgs.append(img)
                lines.append("layer %d %d %d %d %d %d %d %d %d %d %s" % (li, s, n, bg, ce, me, pe, bpp, base, prio, sha(img)))
            backdrop = pals[layers[0][3]][0]
            lines.append("scene %d %d 256 256 %s %s" % (li, s, sha(composite(layers, imgs, backdrop)), name))
        d = fs.read(SUBRES % lang)
        lens = struct.unpack_from("<4I", d, 0)
        q = 16
        for sec in range(4):
            vals = struct.unpack_from("<%dh" % (lens[sec] // 2), d, q)
            q += lens[sec]
            lines.append("subres %d %d %d %s" % (li, sec, len(vals), " ".join(str(v) for v in vals)))
        jobs = job_lines(fs, li, data, pals)
        lines.extend(jobs)
    pak = fs.pak(CURVE_IDX, CURVE_PAK)
    for e in range(pak.count()):
        curves = read_curves(pak.read(e))
        for ch, keys in enumerate(curves):
            for k, (t, v) in enumerate(keys):
                lines.append("key %d %d %d %d %d" % (e, ch, k, t, v))
            last = keys[-1][0] if keys else 0
            for t in range(-2, last + 4):
                lines.append("curve %d %d %d %d" % (e, ch, t, eval_curve(keys, t)))
    with open(os.path.join(out, "nc.txt"), "w") as f:
        f.write("\n".join(lines) + "\n")
    print("%s: %d cases" % (out, len(lines)))
    return 0


def job_lines(fs, li, data, pals):
    """ItemInfo_UploadJobLabel (ItemInfoDetailView.c:206-226): the atlas
    index is the id's position in gJobLabelIdsByAtlasIndexStorage, 0 when
    absent (JobLabel_GetAtlasIndex.c:7-16); four 4-tile runs copied from
    nc 0x40 at ((index >> 2) << 6) + (index % 4) * 8 tiles and the row
    below (+0x400) into 16 OBJ tiles shown as two 32 x 16 parts (lists
    0x26-0x28 parts 5-6) in bank 7 of OBJ palette 0x2a."""
    a9 = fs.rom.arm9()
    ids = a9[JOB_IDS - 0x02000000:JOB_IDS - 0x02000000 + 57]
    _, chars = read_block(data[0x40])
    cols = pals[0x2a]
    out = []
    for job in JOB_SAMPLES:
        atlas = 0
        i = 0
        while i < 57 and ids[i] != 0:
            if ids[i] == job:
                atlas = i
                break
            i += 1
        base = (((atlas >> 2) << 6) + (((atlas << 30) & 0xffffffff) >> 27)) * 0x20
        tex = (chars[base:base + 0x80] + chars[base + 0x400:base + 0x480] +
               chars[base + 0x80:base + 0x100] + chars[base + 0x480:base + 0x500])
        img = bytearray(64 * 16 * 4)
        for part in range(2):          # 1D mapping: part 0 tiles 0-7, part 1 tiles 8-15
            for y in range(16):
                for x in range(32):
                    t = part * 8 + (y // 8) * 4 + x // 8
                    c = (tex[t * 32 + (y % 8) * 4 + (x % 8) // 2] >> (4 * (x & 1))) & 15
                    if c:
                        o = (y * 64 + part * 32 + x) * 4
                        img[o:o + 4] = bytes(ds_rgb(cols[7 * 16 + c]) + (255,))
        out.append("job %d %d %s" % (li, job, sha(img)))
    return out


if __name__ == "__main__":
    sys.exit(main(sys.argv))
