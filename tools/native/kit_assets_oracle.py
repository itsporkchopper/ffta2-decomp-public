#!/usr/bin/env python3
"""Expected values for the kit's asset catalog (port/kit/kit_assets.c),
from the repo's Python tools (ffta2fs, ffta2sprite, ffta2dsl) and decoders
written here from the cited game code. port/tests/kit_assets_test.sh runs it.

    python3 tools/native/kit_assets_oracle.py ROM OUT.txt

OUT.txt (game data: keep it under build/) has one case per line. Pixels
are hashed: SHA1 is the SHA-1 of the image's RGBA bytes (R G B A per
pixel, row-major, premultiplied as (c * a + 127) // 255, colours through
port/ui/canvas.c ui_rgb555: c << 3 | c >> 3).

  tex I ID W H FORMAT GX RECTS PALBYTES BANKS SIZE
                     texture I (pc.idx order) at pc ref ID ("S" or "S.J")
  rect I K X Y W H   its rectangle K
  bank I B SHA1      its image with palette bank B
  name NAME LOCAL    a texture name the code or data uses (LOCAL 1 for the
                     20 localized names)
  find NAME LANG I   the texture NAME loads in language LANG (0-3)
  unnamed I          a texture no name in any language loads
  color I RGBA       menu_color.bin colour I as hex 0xAABBGGRR
  memtex PATH W H FORMAT GX PALBYTES PALOFF SIZE SHA1
  node I SHA1        worldmap/node_gra.bin record I
  patch NODE AREA X Y W H SHA1   kakusi patch (rect in pixels)
  area A MASK SHA1   area picture with the hidden nodes in MASK revealed
  plt PATH N SHA1    palette file: N colours, SHA1 of their RGBA
  sprite PATH COUNT
  frame PATH I PALETTE ID QUADS X Y KIND W H SHA1   (PALETTE "-" = own)
  status I FLAG RECT SEL   gUnitActorFirstStatusIconFlag row I
  count KIND N       face / unit / item
  unitimg E N        atl entry E's image count
  size PATH FIELD ROMOFF ROMBYTES   where PATH's pc.idx size lives (FIELD
                     bucket: the 9-byte bucket; word: a u32 of words)
"""

import hashlib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import ffta2dsl  # noqa: E402
import ffta2fs  # noqa: E402
import ffta2sprite as S  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LANGS = ("us", "de", "es", "fr")
GX = {0: 2, 1: 3, 2: 4, 4: 1, 5: 6}                 # UiTexture_ResolveHardwareFormat
BANK_BYTES = {2: 8, 3: 0x20, 4: 0x200, 1: 0x40, 6: 0x10}
BPP = {2: 2, 3: 4, 4: 8, 1: 8, 6: 8}


def ds_rgb(c):
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    return tuple(v << 3 | v >> 3 for v in (r, g, b))


def pm(rgb, a):
    return bytes([(v * a + 127) // 255 for v in rgb] + [a])


def sha(b):
    return hashlib.sha1(bytes(b)).hexdigest()


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def index_alpha(hw, b):
    """(index, alpha) of an 8-bit texel byte for GX formats 1, 6, 4."""
    if hw == 1:
        return b & 31, (b >> 5) * 255 // 7
    if hw == 6:
        return b & 7, (b >> 3) * 255 // 31
    return b, 0 if b == 0 else 255


def decode(tx, hw, w, h, colour):
    """W x H texels of TX (GX format HW, lowest bits leftmost); COLOUR(index,
    alpha) gives the RGBA bytes. Built per byte value, joined."""
    n = w * h
    bpp = BPP[hw]
    if bpp == 8:
        lut = [colour(*index_alpha(hw, b)) for b in range(256)]
        return b"".join(lut[b] for b in tx[:n])
    per = 8 // bpp
    mask = (1 << bpp) - 1
    px = [colour(v, 0 if v == 0 else 255) for v in range(1 << bpp)]
    lut = [b"".join(px[(b >> (k * bpp)) & mask] for k in range(per)) for b in range(256)]
    return b"".join(lut[b] for b in tx[:n // per])


def plain_palette(pal, nbytes):
    """Colour index -> RGBA, an index past the palette transparent
    (port/ui/view_travel.c area_picture)."""
    cols = [ds_rgb(u16(pal, 2 * i)) for i in range(nbytes // 2)]

    def colour(v, a):
        return pm(cols[v], a) if v < len(cols) else bytes(4)
    return colour


def ui_bank(t, bank):
    """art.c tex_decode with the palette shifted BANK banks: index past the
    palette's colour count magenta, colours past its end colour 0x0000."""
    pb = t.palette_bytes
    shift = bank * BANK_BYTES[t.hw]
    ncol = min(pb // 2, 256)
    cols = []
    for i in range(ncol):
        o = shift + 2 * i
        cols.append(ds_rgb(u16(t.data, t.palette_offset + o)) if o + 2 <= pb else (0, 0, 0))

    def colour(v, a):
        return pm(cols[v] if v < ncol else (255, 0, 255), a)
    return decode(t.data[t.texel_offset:], t.hw, t.width, t.height, colour)


def overlay(rom, ov):
    for i in range(rom.ov9_size // 32):
        row = struct.unpack_from("<8I", rom.data, rom.ov9_off + i * 32)
        if row[0] == ov:
            s, e = rom.fat[row[6]]
            return row[1], rom.data[s:e]
    raise KeyError(ov)


def cstr(blob, o):
    return blob[o:blob.index(b"\0", o)].decode("ascii")


def symbol_strings(fs, pattern):
    """[(symbol, string)] for symbols matching PATTERN in ARM9 and the
    overlays' symbols.txt, read from this ROM."""
    import glob
    out = []
    files = [os.path.join(ROOT, "config/usa/arm9/symbols.txt")]
    files += sorted(glob.glob(os.path.join(ROOT, "config/usa/arm9/overlays/*/symbols.txt")))
    for f in files:
        m = re.search(r"overlays/ov(\d+)/", f)
        base, blob = overlay(fs.rom, int(m.group(1))) if m else (0x02000000, fs.rom.arm9())
        with open(f) as fh:
            for line in fh:
                mm = re.match(r"(\w+) kind:data\S* addr:0x([0-9a-f]+)", line)
                if mm and re.search(pattern, mm.group(1)):
                    o = int(mm.group(2), 16) - base
                    if 0 <= o < len(blob) and b"\0" in blob[o:o + 64]:
                        s = blob[o:blob.index(b"\0", o)]
                        if re.match(rb"^[A-Za-z0-9_]+$", s):
                            out.append((mm.group(1), s.decode("ascii")))
    return out


def ref_size_field(fs, path):
    """(field, rom offset) where pc.idx keeps PATH's size: the bucket for a
    one-file bucket or a list's first sub-entry, else the sub-entry's u32."""
    pc = fs.pc
    r = pc.resolve(path)
    idx_off, _ = fs.rom.file_range("master/pc.idx")
    slot = ffta2fs.hash_path(path, pc.hash_size)
    if r.sub is None or r.sub == 0:
        return "bucket", idx_off + 8 + 9 * slot
    a = struct.unpack_from("<I", pc.idx, 8 + 9 * slot)[0]
    off = (a >> 1) & 0x1FFFFFF
    q = off + 1
    for j in range(r.sub + 1):
        start = q
        q += 4 if j == 0 else 12
        while pc.idx[q] != 0:
            q += 2
        q += 1
    return "word", idx_off + start + 4


def main(argv):
    if len(argv) != 3:
        sys.stderr.write(__doc__)
        return 2
    with open(argv[1], "rb") as f:
        fs = ffta2fs.GameFS(f.read())
    pc = fs.pc
    lines = []
    put = lines.append

    # ------------------------------------------------------ UI textures
    texs, of_ref = [], {}
    for r in pc.entries():
        if r.extra:
            continue
        t = S.ui_texture_fit(pc.entry_bytes(r))
        if t is None:
            continue
        of_ref[r.id] = len(texs)
        texs.append((r, t))
    for i, (r, t) in enumerate(texs):
        bb = BANK_BYTES[t.hw]
        banks = max(1, t.palette_bytes // bb)
        put("tex %d %s %d %d %d %d %d %d %d %d" % (i, r.id, t.width, t.height, t.format, t.hw, t.rect_count,
                                                   t.palette_bytes, banks, len(t.data)))
        for k, (x, y, w, h) in enumerate(t.rects):
            put("rect %d %d %d %d %d %d" % (i, k, x, y, w, h))
        for b in range(banks):
            if b == 0 or (b + 1) * bb <= t.palette_bytes:
                put("bank %d %d %s" % (i, b, sha(ui_bank(t, b))))

    # Names: localized (gUiTextureLocalizedResourceNames), g*TextureName
    # strings, the DSL files' texture tables, *Texture*NameStorage /
    # *Texture*KeyStorage strings, staff roll pages.
    local = S.dst_local_names(fs)
    cands = set(local)
    cands.update(n for _, n in S.code_texture_names(fs))
    for _, refs in ffta2dsl.dsl_names(fs):
        for r in refs:
            cands.update(ffta2dsl.DslFile(pc.entry_bytes(r)).texture_names)
    # gAuctionTextureNames (ov004 0x0213dee4, 7 pointers) name the textures
    # Auction_CreateTextureFromMemory makes from .tex files
    # (AuctionBidderRuntime.c:436-452), never loaded from dst_bin: their
    # dst_bin paths reach other files only through the 10-bit hash.
    base, blob = overlay(fs.rom, 4)
    memory = set(cstr(blob, struct.unpack_from("<I", blob, 0x0213dee4 - base + 4 * i)[0] - base)
                 for i in range(7))
    cands.update(n for _, n in symbol_strings(fs, r"^g\w*Texture\w*(NameStorage|KeyStorage)$") if n not in memory)
    # StaffRoll_WindowProc (ov015 StaffRollWindowRuntime.c:163-170): the page
    # limit is the first i < 0x36 with threshold[i] >= threshold[i + 1]
    base, blob = overlay(fs.rom, 15)
    th = struct.unpack_from("<55i", blob, 0x02133544 - base)
    limit = next(i for i in range(0x36) if th[i] >= th[i + 1])
    cands.update("sroll_%03d" % n for n in range(1, limit + 1))

    def find(name, lang):
        path = S.DST_LOCAL_FMT % (LANGS[lang], name) if name in local else S.DST_SHARED_FMT % name
        r = pc.resolve(path)
        return of_ref.get(r.id, -1) if r is not None else -1

    names = sorted(n for n in cands if find(n, 0) >= 0)
    reached = set()
    for n in names:
        put("name %s %d" % (n, 1 if n in local else 0))
        for lang in range(4 if n in local else 1):
            i = find(n, lang)
            put("find %s %d %d" % (n, lang, i))
            reached.add(i)
    for i in range(len(texs)):
        if i not in reached:
            put("unnamed %d" % i)

    # ------------------------------------------------------ menu colours
    d = fs.read("menu/dst_bin/menu_color.bin")
    for i in range(len(d) // 2):
        r, g, b = ds_rgb(u16(d, 2 * i))
        put("color %d 0x%08x" % (i, 0xFF000000 | b << 16 | g << 8 | r))

    # -------------------------------------------------- memory textures
    base, blob = overlay(fs.rom, 4)
    res = [cstr(blob, struct.unpack_from("<I", blob, 0x0213dec4 - base + 4 * i)[0] - base) for i in range(8)]
    sd = fs.pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak")
    t8, t9 = sd.read(8), sd.read(9)
    areas = [a for a in range(len(t8) // 8) if a > 0]
    paths = ["worldmap/%02d.tex" % a for a in areas]
    paths += ["worldmap/Air_Line_1.tex", "worldmap/Air_Line_2.tex"]
    paths += ["auction/%s" % res[i] for i in range(8) if i not in (6, 7) and res[i].endswith(".tex")]
    paths += ["auction/%s/%s" % (lang, res[i]) for lang in LANGS for i in (6, 7)]
    texfiles = {}
    for p in paths:
        d = fs.read(p)
        w, h, fmt, pb, po = struct.unpack_from("<hhbxhi", d, 0)
        hw = GX[fmt]
        pal = d[0x10 + po:0x10 + po + pb]
        img = decode(d[0x10:], hw, w, h, plain_palette(pal, pb))
        texfiles[p] = (d, w, h, pb, po)
        put("memtex %s %d %d %d %d %d %d %d %s" % (p, w, h, fmt, hw, pb, po, len(d), sha(img)))

    # ---------------------------------------------------------- world map
    ng = fs.read("worldmap/node_gra.bin")
    for i in range(len(ng) // 0x810):
        rec = ng[i * 0x810:(i + 1) * 0x810]
        po = struct.unpack_from("<i", rec, 8)[0]
        img = decode(rec[0x10:], GX[rec[4]], 32, 48, plain_palette(rec[0x10 + po:0x10 + po + 0x200], 0x200))
        put("node %d %s" % (i, sha(img)))

    def area_of(node):
        for a in range(len(t8) // 8):
            if t8[8 * a + 1] <= node <= t8[8 * a + 2]:
                return a
        return -1

    hidden = [n for n in range(len(t9) // 0x18) if t9[0x18 * n + 0x12]]
    kakusi = {}
    for n in hidden:
        k = fs.read("worldmap/kakusi/node%03d.bin" % n)
        x, y, w, h = struct.unpack_from("<4h", k, 0)
        kakusi[n] = (x, y, w, h, k[8:8 + w * h])
        a = area_of(n)
        d, _, _, pb, po = texfiles["worldmap/%02d.tex" % a]
        img = decode(k[8:], 3, 2 * w, h, plain_palette(d[0x10 + po:0x10 + po + pb], pb))
        put("patch %d %d %d %d %d %d %s" % (n, a, 2 * x, y, 2 * w, h, sha(img)))
    for a in areas:
        d, w, h, pb, po = texfiles["worldmap/%02d.tex" % a]
        first, last = t8[8 * a + 1], t8[8 * a + 2]
        for mask in (0, 0xFFFFFFFF):
            tx = bytearray(d[0x10:0x10 + w * h // 2])
            for n in range(first, last + 1):
                if n in kakusi and mask >> (n - first) & 1:
                    x, y, kw, kh, rows = kakusi[n]
                    for j in range(kh):
                        for i in range(kw):
                            at = (w // 2) * (j + y) + x + i
                            if 0 <= at < len(tx):
                                tx[at] = rows[j * kw + i]
            img = decode(bytes(tx), 3, w, h, plain_palette(d[0x10 + po:0x10 + po + pb], pb))
            put("area %d 0x%x %s" % (a, mask, sha(img)))

    # ------------------------------------------------------- palette files
    for p in ["worldmap/s_select.plt", "worldmap/s_01.plt", "worldmap/s_loca.plt", "worldmap/Wolrd_back.plt",
              "worldmap/Wolrd_back_2.plt", "auction/ss_not_rule.plt", "auction/ss_not_rule_sel.plt",
              "auction/ss_rule.plt", "auction/ss_rule_sel.plt", "auction/gauge_pal.plt",
              "menu/icon_rom/itemicon.plt"]:
        d = fs.read(p)
        rgba = b"".join(pm(ds_rgb(u16(d, 2 * i)), 255) for i in range(len(d) // 2))
        put("plt %s %d %s" % (p, len(d) // 2, sha(rgba)))

    # ------------------------------------------------------ SpriteFrame
    # SpriteFrame_QueueTextureUpload.c:7-9, QueuePaletteUpload.c:7-9,
    # GetLayoutData.c, InitRuntime.c:10-15, DrawTransformed.c:49-128.
    def sprite(path):
        d = fs.read(path)
        to, ts, po, ps, lo, _, count, kind = struct.unpack_from("<6H2h", d, 0)
        return d, to * 16, ts * 16, po * 16, ps * 16, lo * 16, count, kind

    def frame(path, index, pal_path):
        d, to, ts, po, ps, lo, count, kind = sprite(path)
        pd = sprite(pal_path or path)
        pal = pd[0][pd[3]:pd[3] + pd[4]]
        hw = {0: 1, 1: 6, 2: 4}[kind]
        fid, roff = struct.unpack_from("<HH", d, lo + 4 * index)
        rec = lo + roff
        nq, toff = struct.unpack_from("<iH", d, rec)
        quads = [struct.unpack_from("<4h", d, rec + 8 + 8 * q) for q in range(nq)]
        x0 = min(q[0] for q in quads)
        y0 = min(q[1] for q in quads)
        x1 = max(q[0] + q[2] for q in quads)
        y1 = max(q[1] + q[3] for q in quads)
        W, H = x1 - x0, y1 - y0
        out = bytearray(W * H * 4)
        at = to + 16 * toff
        for x, y, w, h in quads:
            piece = decode(d[at:at + w * h], hw, w, h, plain_palette(pal, ps))
            for j in range(h):
                for i in range(w):
                    c = piece[4 * (j * w + i):4 * (j * w + i) + 4]
                    if c[3]:
                        o = 4 * ((y - y0 + j) * W + x - x0 + i)
                        out[o:o + 4] = c
            at += w * h
        return fid, nq, x0, y0, kind, W, H, sha(out)

    splash = "char/NaSplash.bin"
    sprites = ["battle/nadircursor.bin", "battle/arrow_card/card.bin"]
    sprites += ["battle/arrow_card/arrow%02d.bin" % i for i in range(1, 9)]
    sprites += ["battle/na_bin_dropitem.bin", splash, "char/NaShadow.bin", "char/NaXLShadow.bin"]
    for p in sprites:
        count = sprite(p)[6]
        put("sprite %s %d" % (p, count))
        for i in range(count):
            put("frame %s %d - %d %d %d %d %d %d %d %s" % ((p, i) + frame(p, i, None)))
            if "arrow_card" in p:
                put("frame %s %d %s %d %d %d %d %d %d %d %s" % ((p, i, splash) + frame(p, i, splash)))

    # ------------------------------------------------------ status icons
    a9 = fs.rom.arm9()
    for i in range(24):
        flag, rect, sel = a9[0x0211E1F8 - 0x02000000 + 3 * i:0x0211E1F8 - 0x02000000 + 3 * i + 3]
        if flag == 0x49:
            break
        put("status %d %d %d %d" % (i, flag, rect, sel))

    # ------------------------------------------------------------ counts
    f = fs.pak("menu/face_rom/face_rom.idx", "menu/face_rom/face.pak")
    n = 0
    for c in range(1, f.count()):
        if f.entry(c).type >= 5:
            break
        n = c
    put("count face %d" % n)
    a = fs.pak(S.ATL_IDX, S.ATL_PAK)
    put("count unit %d" % a.count())
    for e in range(a.count()):
        put("unitimg %d %d" % (e, a.read(e)[0x20]))
    n = 0
    for b in range(3):
        k = len(fs.read("menu/icon_rom/itemicon%02d.pak" % b)) // 0x80
        n += min(k, 256)
        if k < 256:
            break
    put("count item %d" % n)

    # ------------------------------------------- size fields (truncation)
    trunc = ["worldmap/01.tex", "auction/Auc_Tip.tex", "worldmap/node_gra.bin", "worldmap/s_01.plt",
             "battle/nadircursor.bin", "menu/dst_bin/menu_color.bin", "menu/dst_bin/status_icon_dst.bin",
             "menu/dst_bin/us/shop_menu_dst.bin", "worldmap/kakusi/node035.bin", "battle/arrow_card/card.bin"]
    for p in trunc:
        field, off = ref_size_field(fs, p)
        put("size %s %s %d %d" % (p, field, off, len(fs.read(p))))

    with open(argv[2], "w") as fh:
        fh.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
