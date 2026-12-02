#!/usr/bin/env python3
"""Expected images for the C art loader (port/ui/art.c), from
tools/ffta2sprite.py. port/tests/art_test.sh runs it.

    python3 tools/native/art_oracle.py ROM OUT/

Writes into OUT/ (game data: keep it under build/) art.txt, one line per
case, and the RGBA files it names (W x H x 4 bytes, R G B A, premultiplied):

  tex NAME W H FILE|-   art_ui_texture(NAME): the UI texture the game's
                        UiTexture_GetOrLoad loads (localized names from
                        us/, the rest shared; ffta2sprite.ui_texture_fit)
  face ID W H FILE      art_face(ID), the face assembled from its rectangle
                        pairs as UiTexture_DrawPairedRectList draws it
  face ID missing       an entry the pak marks as having no file
  skin STYLE W H BORDER FILE   art_window_skin(STYLE)
  item ID W H FILE      art_item_icon(ID)
  unit ENTRY IMAGE W H FILE   art_unit_image(ENTRY, IMAGE)

Pixels are ffta2sprite.UiTexture.image() with two changes so they equal the
port's: palette colours go through the DS output path (port/ui/canvas.c
ui_rgb555: c << 3 | c >> 3, not ffta2sprite's (c * 255 + 15) // 31), and
colour channels are premultiplied by alpha as (c * a + 127) // 255.

Faces, window skins and item icons are assembled here from the cited game
code, the same rules port/ui/art.c follows, so for those three this oracle
checks the C against an independent reading, not against a separate tool.
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import ffta2fs  # noqa: E402
import ffta2sprite as S  # noqa: E402

LANG = "us"
# One texture per UI texture format: GX 2 (4 colours), 3 (16), 4 (256),
# 1 (A3I5), 6 (A5I3); plus the three window frame textures.
PIXEL_TEXTURES = ["win_title", "shop_menu", "cha_make_8bit", "battle_clear", "report_8bit",
                  "win_sys_1", "win_sys_2", "win_sys_3"]
# Names the code passes (Obj_CreateFramedWindow.c:143, :157;
# Obj_GetListFrameTextureRects.c:11-35; UiTexture_GetOrLoad callers) whose
# localized and shared files differ or that are only shared.
EXTRA_NAMES = ["win_sys_1", "win_sys_2", "win_sys_3", "win_sys_2_1", "win_misk", "win_event"]
FACES = [0, 1, 2, 3, 4, 5]
# Banks 0-2 (ItemIcon_GetBankIndex.c:4-7), odd and even, id >= 0x300 (bank
# 2 again). 635-767 are filler squares (art.h), so none is listed.
ITEMS = [1, 2, 37, 100, 255, 256, 301, 512, 600, 633, 0x305]

# (texture, palette bank) per style: Obj_CreateFramedWindow.c:143 (frameStyle
# 0), Obj_GetListFrameTextureRects.c:11 (list frame style 0),
# Obj_CreateFramedWindow.c:157 (frameStyle 2). Bank 1 is what
# Obj_GetWindowPaletteIndex.c:5 returns outside scene 2 submode 0 and
# scene 3; ART_WINDOW_FIELD (0x10) asks for bank 0. A bank past the
# texture's palette falls back to bank 0 (art.h).
SKINS = [(0, "win_sys_1", 1), (1, "win_sys_2", 1), (2, "win_sys_3", 1),
         (0x10, "win_sys_1", 0), (0x11, "win_sys_2", 0)]
# UiTexture_GetPaletteBankByteSize (UiTextureCacheStorage.c:277-289), by GX format.
BANK_BYTES = {2: 8, 3: 0x20, 4: 0x200, 1: 0x40, 6: 0x10}

# atl.pak entries and images (all 261 entries hold 5 images).
UNITS = [(0, 0), (1, 0), (1, 3), (60, 1), (260, 4)]

ICON_PAK = "menu/icon_rom/itemicon%02d.pak"   # gItemIconPakAllocPathFmt
ICON_BHD = "menu/icon_rom/itemicon%02d.bhd"   # gItemIconBhd00Path..02
ICON_PLT = "menu/icon_rom/itemicon.plt"       # gItemIconPalettePath


def ds_rgb(c):
    """port/ui/canvas.c ui_rgb555."""
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    return tuple(v << 3 | v >> 3 for v in (r, g, b))


S.bgr555 = ds_rgb     # palette_rgb looks it up at call time


def premultiply(rgba):
    out = bytearray(rgba)
    for i in range(0, len(out), 4):
        a = out[i + 3]
        for k in range(3):
            out[i + k] = (out[i + k] * a + 127) // 255
    return bytes(out)


def texture(fs, name, local):
    path = S.DST_LOCAL_FMT % (LANG, name) if name in local else S.DST_SHARED_FMT % name
    r = fs.pc.resolve(path)
    return S.ui_texture_fit(fs.pc.entry_bytes(r)) if r is not None else None


def crop(img, w, x, y, cw, ch):
    out = bytearray()
    for yy in range(ch):
        o = ((y + yy) * w + x) * 4
        out += img[o:o + cw * 4]
    return bytes(out)


def paste(dst, dw, x, y, piece, pw, ph):
    for yy in range(ph):
        o = ((y + yy) * dw + x) * 4
        dst[o:o + pw * 4] = piece[yy * pw * 4:(yy + 1) * pw * 4]


def face(t):
    """UiTexture_DrawPairedRectList.c:30-53: source rect i is drawn at
    x + dst.x, y - dst.y (unmirrored); the image is the pieces' bounding box."""
    w, h, img = t.image()
    n = t.rect_count // 2
    srcs, dsts = t.rects[:n], t.rects[n:]
    x0 = min(d[0] for d in dsts)
    x1 = max(d[0] + s[2] for s, d in zip(srcs, dsts))
    y0 = min(-d[1] for d in dsts)
    y1 = max(-d[1] + s[3] for s, d in zip(srcs, dsts))
    W, H = x1 - x0, y1 - y0
    out = bytearray(W * H * 4)
    for s, d in zip(srcs, dsts):
        paste(out, W, d[0] - x0, -d[1] - y0, crop(img, w, s[0], s[1], s[2], s[3]), s[2], s[3])
    return W, H, bytes(out)


def skin(t, bank):
    """Obj_CreateFramedWindow.c:141-267 / Obj_CreateListWindow.c:120-236:
    rect i is frame piece i, laid out 3 x 3 (pieces 0-2 top row). The
    natural-size image puts each piece at its own source size."""
    bb = BANK_BYTES[t.hw]
    if (bank + 1) * bb > t.palette_bytes:
        bank = 0
    po, pb = t.palette_offset, t.palette_bytes
    d = t.data[:po] + t.data[po + bank * bb:po + pb] + bytes(bank * bb)
    w, h, img = S.UiTexture(d, False, exact=po + pb).image()
    r = t.rects[:9]
    b = r[0][2]
    cols, rows = [r[0][2], r[4][2], r[2][2]], [r[0][3], r[4][3], r[6][3]]
    W, H = sum(cols), sum(rows)
    out = bytearray(W * H * 4)
    y = 0
    for j in range(3):
        x = 0
        for i in range(3):
            rx, ry, rw, rh = r[3 * j + i]
            assert (rw, rh) == (cols[i], rows[j])
            paste(out, W, x, y, crop(img, w, rx, ry, rw, rh), rw, rh)
            x += cols[i]
        y += rows[j]
    return W, H, b, bytes(out)


def item_icon(fs, item):
    """ItemIconBankLoads.c:140-163: bank ItemIcon_GetBankIndex(id), 0x80
    bytes at (id & 0xff) << 7, palette nibble bhd[4 + (id >> 1)] & 3 (high
    nibble for odd ids) selecting 16 colours of itemicon.plt
    (ItemIcon_CreateTextureStrip.c:29-34: 16 x 16, GX format 3)."""
    bank = min(max(item >> 8, 0), 2)
    i = item & 0xff
    pak = fs.pc.read(ICON_PAK % bank)
    bhd = fs.pc.read(ICON_BHD % bank)
    plt = fs.pc.read(ICON_PLT)
    nib = (bhd[4 + (i >> 1)] >> (4 if i & 1 else 0)) & 3
    pal = S.palette_rgb(plt, nib * 0x20, 16)
    out = bytearray()
    for p in range(256):
        v = (pak[(i << 7) + p // 2] >> (4 * (p & 1))) & 15
        r, g, b = pal[v]
        out += bytes((r, g, b, 0 if v == 0 else 255))
    return 16, 16, bytes(out)


def unit_image(fs, entry, image):
    """menu/atl_rom/atl.pak entry ENTRY (docs/formats/sprites.md "Menu
    unit images"): 16 colours at 0, image IMAGE at 0x21 + 0x280 * IMAGE,
    20 4bpp tiles four to a row (MenuGraphics_BeginUnitBg2ImageLoad.c:29-48),
    colour 0 transparent."""
    a = S.Atl(fs.pak(S.ATL_IDX, S.ATL_PAK).read(entry))
    return 32, 40, a.image(image)[2]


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

    def put(name, data):
        with open(os.path.join(out, name), "wb") as f:
            f.write(premultiply(data))
        return name

    local = S.dst_local_names(fs)
    names = list(local)
    for _, n in S.code_texture_names(fs):
        if n not in names:
            names.append(n)
    for n in EXTRA_NAMES:
        if n not in names:
            names.append(n)
    for n in names:
        t = texture(fs, n, local)
        if t is None:
            continue
        f = "-"
        if n in PIXEL_TEXTURES:
            f = put("tex_%s.rgba" % n, t.image()[2])
        lines.append("tex %s %d %d %s" % (n, t.width, t.height, f))
    pak = fs.pak(S.FACE_IDX, S.FACE_PAK)
    for i in FACES:
        e = pak.entry(i)
        if e.type:
            lines.append("face %d missing" % i)
            continue
        w, h, img = face(S.UiTexture(pak.read(i), paired=True, exact=e.record.exact_size))
        lines.append("face %d %d %d %s" % (i, w, h, put("face_%d.rgba" % i, img)))
    for style, name, bank in SKINS:
        w, h, b, img = skin(texture(fs, name, local), bank)
        lines.append("skin %d %d %d %d %s" % (style, w, h, b, put("skin_%d.rgba" % style, img)))
    for item in ITEMS:
        w, h, img = item_icon(fs, item)
        lines.append("item %d %d %d %s" % (item, w, h, put("item_%d.rgba" % item, img)))
    for entry, image in UNITS:
        w, h, img = unit_image(fs, entry, image)
        lines.append("unit %d %d %d %d %s" % (entry, image, w, h, put("unit_%d_%d.rgba" % (entry, image), img)))
    with open(os.path.join(out, "art.txt"), "w") as f:
        f.write("\n".join(lines) + "\n")
    print("%s: %d cases" % (out, len(lines)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
