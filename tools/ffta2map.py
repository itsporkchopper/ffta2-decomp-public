#!/usr/bin/env python3
"""Battle map files: MapCtrl.bin, MapData/TexData/PlttData, master/effect_file.bin.

docs/formats/map.md and docs/formats/effect-file.md give the field tables
with the src file:line of every read; this tool mirrors them.

  map/rom/MapCtrl.bin   one 0x14-byte record per map: id, texture and
                        palette entry counts, VRAM transfer byte counts
                        (MapResourceLoad.c:4-10, 13-18, 158-207, 357-363)
  MapData.dat entry N   "MapData " file: u8 section offset +0x10, u8 count
                        +0x11, then sections (u32 tag, u32 size); tags from
                        gMapResourceSectionTags: PRTS PANL TEX  PLTT ANIM
                        BACK CLIP (Map_InitializeResourceSectionsAndAnimations.c)
  TexData.dat entry     raw texels, uploaded to texture VRAM offset 0
  PlttData.dat entry    raw BGR555 palette, uploaded to palette VRAM 0x2e00

    ffta2map.py list               one line per map
    ffta2map.py info N             parsed fields of map record N
    ffta2map.py fields             the field tables (offset, size, name, read by)
    ffta2map.py dump [OUTDIR]      JSON per map + texture and map PNGs
                                   (default build/maps; eyeball only)
    ffta2map.py effect             effect_file.bin: loader, readers, statistics
    ffta2map.py check              acceptance; exit 1 on any failure

Files are read through tools/ffta2fs.py. Dumps contain game data and go
under build/ only.
"""

import json
import os
import struct
import sys
from collections import Counter, OrderedDict

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
if TOOLS not in sys.path:
    sys.path.insert(0, TOOLS)
import ffta2png  # noqa: E402

CTRL_PATH = "map/rom/MapCtrl.bin"
MAP_PAK = ("map/rom/MapData.idx", "map/rom/MapData.dat")
TEX_PAK = ("map/rom/TexData.idx", "map/rom/TexData.dat")
PAL_PAK = ("map/rom/PlttData.idx", "map/rom/PlttData.dat")
EFFECT_PATH = "master/effect_file.bin"
OUTDIR = os.path.join(ROOT, "build", "maps")

# gMapResourceSectionTags (0x0211cba8): 7 pointers to 4-byte tags; the
# index is the slot in the map context (Map_FindResourceSectionType.c:26-29,
# Map_InitializeResourceSectionsAndAnimations.c:29-37). `check` reads the
# table from the ROM and compares.
TAGS = [b"PRTS", b"PANL", b"TEX ", b"PLTT", b"ANIM", b"BACK", b"CLIP"]
TAGS_SYMBOL = "gMapResourceSectionTags"

# Map context VRAM defaults (Map_ResetViewAndRenderState.c:33-36).
TEXTURE_VRAM_BASE = 0
TEXTURE_VRAM_LIMIT = 0x2a000
PALETTE_VRAM_BASE = 0x2e00
PALETTE_VRAM_LIMIT = 0x1000

# NITRO TEXIMAGE_PARAM formats (the value goes to bits 26-28 unchanged:
# gMapTextureFormatMap is the identity, MapTextureGeometry.c:52, 74).
FORMATS = {0: "none", 1: "a3i5", 2: "pltt4", 3: "pltt16", 4: "pltt256", 5: "comp4x4", 6: "a5i3", 7: "direct"}
BITS_PER_TEXEL = {1: 8, 2: 2, 3: 4, 4: 8, 6: 8, 7: 16}
PALETTE_COLORS = {1: 32, 2: 4, 3: 16, 4: 256, 6: 8}

# Field tables: (offset, size, name, evidence). evidence None = no reader.
# Sizes are in bytes; bit fields name the bits read.
F_HEADER = [
    (0x00, 8, "magic 'MapData '", None),
    (0x08, 4, "u32 (0x100 in every file)", None),
    (0x0c, 4, "u32 file size", None),
    (0x10, 1, "u8 offset of the first section", "Map_InitializeResourceSectionsAndAnimations.c:26"),
    (0x11, 1, "u8 section count", "Map_InitializeResourceSectionsAndAnimations.c:41"),
]
F_SECTION = [
    (0x00, 4, "tag", "Map_FindResourceSectionType.c:26"),
    (0x04, 4, "u32 section size, header included", "Map_InitializeResourceSectionsAndAnimations.c:39"),
]
F_PRTS = [
    (0x08, 2, "u16 quad count", "Map_InitializeResourceSectionsAndAnimations.c:60; Map_SortLayerQuadsAndRemapAnimations.c:47"),
    (0x0a, 2, "u16", None),
]
F_QUAD = []
for _v in range(4):
    F_QUAD += [
        (12 * _v + 0, 2, "v%d s16 x" % _v, "Map_DrawBatchedLayerQuads.c:127; Map_DrawLayerQuadsIndividually.c:139"),
        (12 * _v + 2, 2, "v%d s16 y" % _v, "Map_DrawBatchedLayerQuads.c:128; Map_DrawLayerQuadsIndividually.c:140"),
        (12 * _v + 4, 2, "v%d s16 z" % _v,
         "Map_SortLayerQuadsAndRemapAnimations.c:217-218; Map_DrawLayerQuadsIndividually.c:127-128" if _v == 0 else None),
        (12 * _v + 6, 2, "v%d s16 u" % _v, "Map_DrawBatchedLayerQuads.c:124; Map_DrawLayerQuadsIndividually.c:136"),
        (12 * _v + 8, 2, "v%d s16 v" % _v, "Map_DrawBatchedLayerQuads.c:125; Map_DrawLayerQuadsIndividually.c:137"),
        (12 * _v + 10, 2, "v%d u16" % _v, None),
    ]
F_QUAD += [
    (0x30, 2, "u16", None),
    (0x32, 1, "u8 TEX descriptor index (group head only)", "Map_DrawBatchedLayerQuads.c:75; Map_DrawLayerQuadsIndividually.c:92"),
    (0x33, 1, "u8 PLTT descriptor index; sort key of individual quads",
     "Map_DrawBatchedLayerQuads.c:76; Map_DrawLayerQuadsIndividually.c:93; Map_SortLayerQuadsAndRemapAnimations.c:117, 164-172"),
    (0x34, 1, "u8 alpha (individual quads)", "Map_DrawLayerQuadsIndividually.c:125"),
    (0x35, 1, "u8 depth mode 0-3", "Map_SortLayerQuadsAndRemapAnimations.c:216-221; Map_DrawLayerQuadsIndividually.c:126-131"),
    (0x36, 1, "u8 visibility group bit", "Map_DrawBatchedLayerQuads.c:95-96; Map_DrawLayerQuadsIndividually.c:99-100"),
    (0x37, 1, "u8 translation z; sort key of batched quads",
     "Map_SortLayerQuadsAndRemapAnimations.c:89, 140-147; Map_DrawBatchedLayerQuads.c:81-85; Map_DrawLayerQuadsIndividually.c:148"),
    (0x38, 2, "u16 bit 0 individual, bits 1-8 polygon id selector",
     "Map_SortLayerQuadsAndRemapAnimations.c:58, 70; Map_DrawLayerQuadsIndividually.c:151"),
    (0x3a, 2, "u16 vertex z, overwritten at load", "written by Map_SortLayerQuadsAndRemapAnimations.c:216-221"),
]
QUAD = 0x3c
F_PANL = [
    (0x08, 1, "u8 width (tiles)", "Map_GetCell.c:19, 21; Map_InitializeTileBoundsAndHighlightGrid.c:30"),
    (0x09, 1, "u8 height (tiles)", "Map_GetCell.c:20; Map_InitializeTileBoundsAndHighlightGrid.c:31"),
    (0x0a, 2, "u16", None),
]
F_CELL = [
    (0x0, 1, "u8 height", "Map_GetTileHeight.c:12; Map_CalculateFlaggedNeighborDepthOffset.c:42"),
    (0x1, 1, "u8", None),
    (0x2, 1, "u8 bits 2-5 neighbour depth flags", "Map_CalculateFlaggedNeighborDepthOffset.c:22-32"),
    (0x3, 1, "u8", None),
    (0x4, 4, "u32 tile flags", "Map_GetMaskedTileFlags.c:13; Map_GetTileSlopeCodes.c:14-18; Map_IsTileCellValid.c:13"),
    (0x8, 1, "u8 half 0: bits 0-3 right edge, 4-7 depth bias", "Map_DrawTileGeometry.c:45, 48; Map_DrawVisibleTileGeometry.c:90, 92"),
    (0x9, 1, "u8 half 1: bits 0-3 right edge, 4-7 depth bias", "Map_DrawTileGeometry.c:45, 48; Map_DrawVisibleTileGeometry.c:90, 92"),
    (0xa, 2, "u16", None),
]
CELL = 12
F_TEX = [
    (0x08, 1, "u8 descriptor count", None),
    (0x09, 7, "padding", None),
]
F_TEXDESC = [
    (0x0, 2, "u16 width (texels, power of two)", "MapTextureGeometry.c:16-27"),
    (0x2, 2, "u16 height (texels, power of two)", "MapTextureGeometry.c:28-40"),
    (0x4, 1, "u8 TEXIMAGE_PARAM format", "MapTextureGeometry.c:41-44, 50-52"),
    (0x5, 1, "u8", None),
    (0x6, 2, "u16", None),
    (0x8, 4, "u32 offset added to the texture VRAM base", "MapTextureGeometry.c:48, 51"),
]
F_PLTT = [
    (0x08, 1, "u8 descriptor count", None),
    (0x09, 7, "padding", None),
]
F_PALDESC = [
    (0x0, 1, "u8 format (selects the PLTT_BASE shift)", "MapTextureGeometry.c:62, 67-68"),
    (0x1, 1, "u8", None),
    (0x2, 2, "u16 byte offset added to the palette VRAM base", "MapTextureGeometry.c:63, 69"),
]
F_ANIM = [
    (0x08, 1, "u8 animation count", "Map_InitializeResourceSectionsAndAnimations.c:63, 84; Map_ProcessRuntimeState.c:61; Map_FindTextureAnimationById.c:33"),
    (0x09, 3, "padding", None),
]
F_ANIMDEF = [
    (0x00, 1, "u8 animation id", "Map_FindTextureAnimationById.c:30"),
    (0x01, 1, "u8 frame count", "Map_InitializeResourceSectionsAndAnimations.c:77; Map_StartTextureAnimationRange.c:11-12"),
    (0x02, 2, "u16 updates per frame", "Map_InitializeResourceSectionsAndAnimations.c:78; Map_StepTextureAnimation.c:23; Map_StartTextureAnimationRange.c:23"),
    (0x04, 2, "u16 initial delay (updates)", "Map_InitializeResourceSectionsAndAnimations.c:79"),
    (0x06, 2, "u16 record count", "Map_ApplyTextureAnimationFrame.c:13; Map_SortLayerQuadsAndRemapAnimations.c:205"),
    (0x08, 1, "u8 record stride (bytes)", "Map_ApplyTextureAnimationFrame.c:11; Map_SortLayerQuadsAndRemapAnimations.c:202"),
    (0x09, 3, "padding", None),
    (0x0c, 4, "u32 flags: bit 0 starts running, bit 1 loops",
     "Map_InitializeResourceSectionsAndAnimations.c:80; Map_StepTextureAnimation.c:16; Map_IsTextureAnimationLooping.c:8"),
    (0x10, 2, "u16 offset of the records (from the definition)", "Map_ApplyTextureAnimationFrame.c:5; Map_SortLayerQuadsAndRemapAnimations.c:187"),
    (0x12, 2, "u16", None),
]
ANIMDEF = 0x14
F_ANIMREC = [
    (0x0, 2, "u16 quad index (file order, remapped at load)", "Map_ApplyTextureAnimationCoordinates.c:8, 10; Map_SortLayerQuadsAndRemapAnimations.c:194-195"),
    (0x2, 2, "u16", None),
    (0x4, 4, "frames: s16 u, s16 v of vertex 0, one pair per frame", "Map_ApplyTextureAnimationCoordinates.c:9, 13-20"),
]
F_BACK = [
    (0x08, 1, "u8 record count", "Scene3D_InitializeEnvironmentContext.c:82"),
    (0x09, 3, "padding", None),
]
F_BACKREC = [
    (0x0, 1, "u8 palette variant key", "Scene3D_InitializeEnvironmentContext.c:89"),
    (0x1, 1, "u8 request byte key", "Scene3D_InitializeEnvironmentContext.c:89"),
    (0x2, 2, "u16 Weather_%02d id (0xffff none)", "Scene3D_UpdateWeatherAndBackdropState.c:51-64"),
    (0x4, 2, "u16 Backdrop_%02d id (0xffff none)", "Scene3D_UpdateWeatherAndBackdropState.c:65-76"),
    (0x6, 1, "u8 third key or 0xff", "Scene3D_InitializeEnvironmentContext.c:87-88"),
    (0x7, 1, "u8", None),
]
F_CLIP = [
    (0x08, 1, "u8 rectangle count", "Map_GetRectangleCutoutCount.c:9; Map_HasActiveRectangleCutouts.c:11"),
    (0x09, 3, "padding", None),
]
F_CLIPREC = [
    (0x0, 8, "s16 min x, min y, max x, max y", "Graphics_SubtractRectsFromColorQuad.c:32-55 (src/itcm)"),
]
F_CTRL = [
    (0x00, 8, "magic 'MapCtrl '", None),
    (0x08, 4, "u32 (0x100)", None),
    (0x0c, 4, "u32 file size", None),
    (0x10, 1, "u8 (0x14, the record offset; the code uses the constant)", None),
    (0x11, 1, "u8 record count", "MapResourceLoad.c:363"),
    (0x12, 2, "padding", None),
]
F_CTRLREC = [
    (0x0, 2, "u16 map id", "MapResourceLoad.c:357"),
    (0x2, 1, "u8 TexData entry count", "MapResourceLoad.c:158"),
    (0x3, 1, "u8 PlttData entry count (palette variants)", "MapResourceLoad.c:182, 186"),
    (0x4, 4, "u32 texture transfer bytes", "MapResourceLoad.c:196, 205"),
    (0x8, 2, "u16 palette transfer bytes", "MapResourceLoad.c:207, 217"),
    (0xa, 10, "padding", None),
]
CTRLREC = 0x14

FIELD_TABLES = OrderedDict([
    ("MapCtrl.bin header", F_CTRL), ("MapCtrl.bin record (from +0x14, 0x14 bytes)", F_CTRLREC),
    ("MapData header", F_HEADER), ("section header", F_SECTION),
    ("PRTS", F_PRTS), ("PRTS quad (from +0xc, 0x3c bytes)", F_QUAD),
    ("PANL", F_PANL), ("PANL cell (from +0xc, 12 bytes, row-major)", F_CELL),
    ("TEX", F_TEX), ("TEX descriptor (from +0x10, 12 bytes)", F_TEXDESC),
    ("PLTT", F_PLTT), ("PLTT descriptor (from +0x10, 4 bytes)", F_PALDESC),
    ("ANIM", F_ANIM), ("ANIM definition (offset table at +0xc)", F_ANIMDEF),
    ("ANIM record (stride from the definition)", F_ANIMREC),
    ("BACK", F_BACK), ("BACK record (from +0xc, 8 bytes)", F_BACKREC),
    ("CLIP", F_CLIP), ("CLIP rectangle (from +0xc, 8 bytes)", F_CLIPREC),
])


class Cover(object):
    """Byte accounting: every byte is 'read' (a field some reader reads),
    'unread' (no reader, by field name), 'overwritten' (written at load
    before any read) or 'gap' (between structures)."""

    def __init__(self):
        self.c = Counter()
        self.unread = Counter()

    def table(self, table, base=0, scale=1, label=""):
        for off, size, name, ev in table:
            self.field(size * scale, name, ev, label)

    def field(self, size, name, ev, label=""):
        if ev is None:
            self.c["unread"] += size
            self.unread[(label + " " + name).strip()] += size
        elif ev.startswith("written"):
            self.c["overwritten"] += size
        else:
            self.c["read"] += size

    def add(self, kind, n, name=""):
        self.c[kind] += n
        if kind == "unread":
            self.unread[name] += n

    def total(self):
        return sum(self.c.values())

    def merge(self, other):
        self.c.update(other.c)
        self.unread.update(other.unread)


def u8(b, o):
    return b[o]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def s16(b, o):
    return struct.unpack_from("<h", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


# ---------------------------------------------------------------------------
# MapCtrl.bin
# ---------------------------------------------------------------------------
class MapCtrl(object):
    def __init__(self, data):
        self.data = data
        self.errors = []
        self.cover = Cover()
        self.records = []
        if len(data) < 0x14:
            self.errors.append("MapCtrl.bin shorter than its header")
            return
        self.cover.table(F_CTRL, label="ctrl")
        n = data[0x11]
        if 0x14 + CTRLREC * n > len(data):
            self.errors.append("MapCtrl.bin: %d records run past the end" % n)
            return
        for i in range(n):
            o = 0x14 + CTRLREC * i
            mid, tc, pc, tb, pb = struct.unpack_from("<HBBIH", data, o)
            self.records.append({"map_id": mid, "texture_entries": tc, "palette_entries": pc,
                                 "texture_bytes": tb, "palette_bytes": pb,
                                 "pad": data[o + 0xa:o + CTRLREC]})
            self.cover.table(F_CTRLREC, label="ctrl record")
        tail = len(data) - 0x14 - CTRLREC * n
        if tail:
            self.cover.add("unread", tail, "ctrl after the records")

    def texture_index(self, rec):
        """TexData entry the game loads for record `rec` (MapResourceLoad.c:154-167)."""
        return sum(r["texture_entries"] for r in self.records[:rec])

    def palette_index(self, rec, variant):
        """PlttData entry for record `rec` and palette variant
        (MapResourceLoad.c:178-189): the variant is added only when it is
        below the record's palette entry count."""
        i = sum(r["palette_entries"] for r in self.records[:rec])
        if variant < self.records[rec]["palette_entries"]:
            i += variant
        return i


# ---------------------------------------------------------------------------
# MapData file
# ---------------------------------------------------------------------------
class MapFile(object):
    def __init__(self, data, name="?"):
        self.data, self.name = data, name
        self.errors = []
        self.cover = Cover()
        self.sections = []          # (slot or -1, tag, offset, size)
        self.slot = {}              # slot -> offset (the last one wins, as in the game)
        self.quads, self.cells, self.texdesc, self.paldesc = [], [], [], []
        self.anims, self.back, self.clip = [], [], []
        self.width = self.height = 0
        self.parse()

    # -- header and section walk (Map_InitializeResourceSectionsAndAnimations.c:26-41)
    def parse(self):
        d = self.data
        if len(d) < 0x12:
            self.errors.append("shorter than the header")
            return
        self.cover.table(F_HEADER, label="header")
        cur, count = d[0x10], d[0x11]
        if cur < 0x12:
            self.errors.append("first section at 0x%x overlaps the header" % cur)
            return
        self.cover.add("unread", cur - 0x12, "header padding")
        for i in range(count):
            if cur + 8 > len(d):
                self.errors.append("section %d header at 0x%x past the end" % (i, cur))
                return
            tag, size = d[cur:cur + 4], u32(d, cur + 4)
            if size < 8 or cur + size > len(d):
                self.errors.append("section %d (%r) size 0x%x out of range" % (i, tag, size))
                return
            slot = TAGS.index(tag) if tag in TAGS else -1
            if slot < 0:
                self.errors.append("unknown section tag %r at 0x%x" % (tag, cur))
            elif slot in self.slot:
                self.errors.append("second %r section (the game keeps the last)" % tag)
            self.sections.append((slot, tag, cur, size))
            self.slot[slot] = cur
            self.cover.table(F_SECTION, label="section")
            sec = d[cur:cur + size]
            parser = [self.prts, self.panl, self.tex, self.pltt, self.anim, self.backsec, self.clipsec]
            if slot >= 0:
                parser[slot](sec)
            else:
                self.cover.add("unread", size - 8, "unknown section")
            cur += size
        if cur != len(d):
            self.cover.add("unread", len(d) - cur, "after the last section")
            self.errors.append("%d bytes after the last section" % (len(d) - cur))
        if self.data and u32(d, 0xc) != len(d):
            self.errors.append("header word +0xc 0x%x != size 0x%x" % (u32(d, 0xc), len(d)))

    def _counted(self, sec, tag, hdr_table, first, stride, n):
        self.cover.table(hdr_table, label=tag)
        need = first + stride * n
        if need > len(sec):
            self.errors.append("%s: %d entries of %d bytes from +0x%x run past the section (0x%x)" % (tag, n, stride, first, len(sec)))
            return False
        if need != len(sec):
            self.cover.add("unread", len(sec) - need, tag + " after the entries")
            self.errors.append("%s: %d bytes after the entries" % (tag, len(sec) - need))
        return True

    def prts(self, sec):
        n = u16(sec, 8)
        if not self._counted(sec, "PRTS", F_PRTS, 0xc, QUAD, n):
            return
        for i in range(n):
            q = sec[0xc + QUAD * i:0xc + QUAD * (i + 1)]
            v = [struct.unpack_from("<hhhhhH", q, 12 * k) for k in range(4)]
            f38 = u16(q, 0x38)
            self.quads.append({
                "index": i, "xy": [(a[0], a[1]) for a in v], "z": [a[2] for a in v],
                "uv": [(a[3], a[4]) for a in v], "vertex_u16": [a[5] for a in v],
                "u16_30": u16(q, 0x30), "tex": q[0x32], "pal": q[0x33], "alpha": q[0x34],
                "zmode": q[0x35], "vis": q[0x36], "tz": q[0x37],
                "individual": f38 & 1, "polygon_sel": (f38 >> 1) & 0xff, "f38_rest": f38 >> 9,
                "u16_3a": u16(q, 0x3a)})
            self.cover.table(F_QUAD, label="quad")

    def panl(self, sec):
        w, h = sec[8], sec[9]
        self.width, self.height = w, h
        if not self._counted(sec, "PANL", F_PANL, 0xc, CELL, w * h):
            return
        for i in range(w * h):
            c = sec[0xc + CELL * i:0xc + CELL * (i + 1)]
            self.cells.append({"x": i % w if w else 0, "y": i // w if w else 0, "height": c[0], "b1": c[1],
                               "b2": c[2], "b3": c[3], "flags": u32(c, 4), "half": (c[8], c[9]),
                               "u16_a": u16(c, 0xa)})
            self.cover.table(F_CELL, label="cell")

    def tex(self, sec):
        n = sec[8]
        if not self._counted(sec, "TEX", F_TEX, 0x10, 12, n):
            return
        for i in range(n):
            o = 0x10 + 12 * i
            w, h, fmt, b5, h6, off = struct.unpack_from("<HHBBHI", sec, o)
            self.texdesc.append({"width_field": w, "height_field": h, "width": size_code(w)[1],
                                 "height": size_code(h)[1], "format": fmt, "b5": b5, "u16_6": h6, "offset": off})
            self.cover.table(F_TEXDESC, label="TEX descriptor")

    def pltt(self, sec):
        n = sec[8]
        if not self._counted(sec, "PLTT", F_PLTT, 0x10, 4, n):
            return
        for i in range(n):
            fmt, b1, off = struct.unpack_from("<BBH", sec, 0x10 + 4 * i)
            self.paldesc.append({"format": fmt, "b1": b1, "offset": off})
            self.cover.table(F_PALDESC, label="PLTT descriptor")

    def anim(self, sec):
        n = sec[8]
        self.cover.table(F_ANIM, label="ANIM")
        if 0xc + 4 * n > len(sec):
            self.errors.append("ANIM: %d offsets run past the section" % n)
            return
        self.cover.add("read", 4 * n)   # offset table (Map_InitializeResourceSectionsAndAnimations.c:74)
        offs = [u32(sec, 0xc + 4 * i) for i in range(n)]
        spans = sorted(set(offs))
        used = [False] * len(sec)
        for i in range(0xc + 4 * n):
            used[i] = True
        for i, o in enumerate(offs):
            if o < 0xc + 4 * n or o + ANIMDEF > len(sec):
                self.errors.append("ANIM %d: definition offset 0x%x out of range" % (i, o))
                continue
            aid, fc, iv, dl, rc, st = struct.unpack_from("<BBHHHB", sec, o)
            flags, ro = u32(sec, o + 0xc), u16(sec, o + 0x10)
            a = {"index": i, "offset": o, "id": aid, "frames": fc, "interval": iv, "delay": dl,
                 "records": [], "stride": st, "flags": flags, "records_offset": ro,
                 "pad9": sec[o + 9:o + 0xc], "u16_12": u16(sec, o + 0x12)}
            if o in spans and not used[o]:
                self.cover.table(F_ANIMDEF, label="ANIM definition")
                for k in range(o, o + ANIMDEF):
                    used[k] = True
            if ro < ANIMDEF or st < 4 + 4 * fc and rc:
                self.errors.append("ANIM %d: record offset 0x%x / stride %d too small for %d frames" % (i, ro, st, fc))
            for r in range(rc):
                p = o + ro + st * r
                if p + 4 + 4 * fc > len(sec):
                    self.errors.append("ANIM %d record %d past the section" % (i, r))
                    break
                frames = [struct.unpack_from("<hh", sec, p + 4 + 4 * k) for k in range(fc)]
                a["records"].append({"quad": u16(sec, p), "u16_2": u16(sec, p + 2), "frames": frames})
                if not any(used[p:p + st]):
                    self.cover.table(F_ANIMREC[:2], label="ANIM record")
                    self.cover.add("read", 4 * fc)
                    self.cover.add("unread", st - 4 - 4 * fc, "ANIM record after the frames")
                    for k in range(p, min(p + st, len(sec))):
                        used[k] = True
            self.anims.append(a)
        gap = used.count(False)
        if gap:
            self.cover.add("gap", gap)
            self.errors.append("ANIM: %d bytes outside every definition and record" % gap)

    def backsec(self, sec):
        n = sec[8]
        if not self._counted(sec, "BACK", F_BACK, 0xc, 8, n):
            return
        for i in range(n):
            self.back.append(list(struct.unpack_from("<BBHHBB", sec, 0xc + 8 * i)))
            self.cover.table(F_BACKREC, label="BACK record")

    def clipsec(self, sec):
        n = sec[8]
        if not self._counted(sec, "CLIP", F_CLIP, 0xc, 8, n):
            return
        for i in range(n):
            self.clip.append(struct.unpack_from("<hhhh", sec, 0xc + 8 * i))
            self.cover.table(F_CLIPREC, label="CLIP rectangle")

    # -- the game's draw order (Map_SortLayerQuadsAndRemapAnimations.c:54-181)
    def draw_order(self):
        """(batched, individual, batched groups, individual groups): file
        quad indices in the order the game draws them, and per group
        (key, count). Both sorts are bubble sorts that swap only on '>',
        so they are stable."""
        bat = [q["index"] for q in self.quads if not q["individual"]]
        ind = [q["index"] for q in self.quads if q["individual"]]
        bat.sort(key=lambda i: self.quads[i]["tz"])
        ind.sort(key=lambda i: self.quads[i]["pal"])

        def groups(order, key):
            out = []
            for i in order:
                k = self.quads[i][key]
                for g in out:
                    if g[0] == k:
                        g[1] += 1
                        break
                else:
                    out.append([k, 1])
            return out
        return bat, ind, groups(bat, "tz"), groups(ind, "pal")

    def drawn_descriptors(self):
        """{file quad index: (tex, pal)} the game binds when it draws the
        quad: one pair for all batched quads, taken from the first sorted
        one (Map_DrawBatchedLayerQuads.c:74-76), one pair per palette
        group of individual quads (Map_DrawLayerQuadsIndividually.c:92-93)."""
        bat, ind, bg, ig = self.draw_order()
        out = {}
        if bat:
            head = self.quads[bat[0]]
            for i in bat:
                out[i] = (head["tex"], head["pal"])
        p = 0
        for key, n in ig:
            head = self.quads[ind[p]]
            for i in ind[p:p + n]:
                out[i] = (head["tex"], head["pal"])
            p += n
        return out


def size_code(v):
    """(code, texels) as MapTextureGeometry.c:16-27 derives them: the
    lowest set bit of v >> 3 within 8 tries; none leaves code 0."""
    v >>= 3
    for i in range(8):
        if v & 1:
            return i, 8 << i
        v >>= 1
    return 0, 8


# ---------------------------------------------------------------------------
# Texels
# ---------------------------------------------------------------------------
def texel_rgba(fmt, idx, pal):
    """RGBA of one 8-bit texel in a NITRO format, as the hardware maps it
    (formats 1, 4, 6 are the only ones in the ROM's map textures)."""
    if fmt == 4:
        if idx == 0:   # color 0 transparent: MapTextureGeometry.c:42, 52 (bit 29)
            return (0, 0, 0, 0)
        r, g, b = pal[idx] if idx < len(pal) else (0, 0, 0)
        return (r, g, b, 255)
    if fmt == 6:       # A5I3
        r, g, b = pal[idx & 7] if (idx & 7) < len(pal) else (0, 0, 0)
        return (r, g, b, ((idx >> 3) * 255) // 31)
    if fmt == 1:       # A3I5
        a5 = (idx >> 5) * 4 + (idx >> 5) // 2
        r, g, b = pal[idx & 31] if (idx & 31) < len(pal) else (0, 0, 0)
        return (r, g, b, (a5 * 255) // 31)
    raise ValueError("texture format %d not decoded" % fmt)


def texture_png(tex, width, fmt, pal):
    rows = len(tex) // width
    out = bytearray()
    for i in range(rows * width):
        out += bytes(texel_rgba(fmt, tex[i], pal))
    return ffta2png.png_rgba(width, rows, bytes(out))


def map_png(m, tex, pals):
    """Paint every visible quad in the game's draw order with the
    descriptors the game binds. Eyeball aid only: the hardware sorts by
    depth, this paints in submission order."""
    if not m.quads or not m.texdesc:
        return None
    x0 = min(q["xy"][0][0] for q in m.quads)
    y0 = min(q["xy"][0][1] for q in m.quads)
    x1 = max(q["xy"][2][0] for q in m.quads)
    y1 = max(q["xy"][2][1] for q in m.quads)
    W, H = x1 - x0, y1 - y0
    if W <= 0 or H <= 0 or W * H > 4096 * 4096:
        return None
    canvas = bytearray(4 * W * H)
    width = m.texdesc[0]["width"]
    bat, ind, _, _ = m.draw_order()
    desc = m.drawn_descriptors()
    cache = {}
    for qi in bat + ind:
        q = m.quads[qi]
        ti, pi = desc[qi]
        if ti >= len(m.texdesc) or pi >= len(m.paldesc):
            continue
        fmt = m.texdesc[ti]["format"]
        pd = m.paldesc[pi]
        key = (pd["format"], pd["offset"])
        if key not in cache:
            cache[key] = ffta2png.palette(pals, pd["offset"], PALETTE_COLORS.get(pd["format"], 256))
        pal = cache[key]
        (qx, qy), (qx2, qy2) = q["xy"][0], q["xy"][2]
        (u, v) = q["uv"][0]
        alpha = q["alpha"] if q["individual"] else 31
        for yy in range(qy2 - qy):
            ty, cy = v + yy, qy + yy - y0
            if not (0 <= cy < H):
                continue
            for xx in range(qx2 - qx):
                tx, cx = u + xx, qx + xx - x0
                o = ty * width + tx
                if not (0 <= cx < W) or not (0 <= tx < width) or o >= len(tex) or o < 0:
                    continue
                r, g, b, a = texel_rgba(fmt, tex[o], pal)
                a = a * alpha // 31
                if a == 0:
                    continue
                p = 4 * (cy * W + cx)
                if a == 255:
                    canvas[p:p + 4] = bytes((r, g, b, 255))
                else:
                    da = canvas[p + 3]
                    oa = a + da * (255 - a) // 255
                    for k, c in enumerate((r, g, b)):
                        canvas[p + k] = (c * a + canvas[p + k] * da * (255 - a) // 255) // max(oa, 1)
                    canvas[p + 3] = oa
    return ffta2png.png_rgba(W, H, bytes(canvas))


# ---------------------------------------------------------------------------
# Loading from the ROM
# ---------------------------------------------------------------------------
def fs(rom=None):
    import ffta2fs
    return ffta2fs.open_rom(rom or os.environ.get("FFTA2_ROM") or os.path.join(ROOT, "baserom.nds"))


class Maps(object):
    """Every map as the game loads it: MapCtrl record i, MapData entry i
    (MapResourceLoad.c:143-146), TexData entry texture_index(i),
    PlttData entries palette_index(i, v)."""

    def __init__(self, f):
        self.f = f
        self.ctrl = MapCtrl(f.read(CTRL_PATH))
        self.mapdata = f.pak(*MAP_PAK)
        self.texdata = f.pak(*TEX_PAK)
        self.paldata = f.pak(*PAL_PAK)

    def count(self):
        return len(self.ctrl.records)

    def map(self, i):
        return MapFile(self.mapdata.read(i), "MapData %d" % i)

    def texture(self, i):
        return self.texdata.read(self.ctrl.texture_index(i))

    def palettes(self, i):
        n = max(1, self.ctrl.records[i]["palette_entries"])
        return [self.paldata.read(self.ctrl.palette_index(i, v)) for v in range(n)]


def rom_tags(f):
    """The 7 tags as gMapResourceSectionTags points to them in ARM9."""
    import re
    addr = None
    for line in open(os.path.join(ROOT, "config", "usa", "arm9", "symbols.txt")):
        m = re.match(r"%s\s.*addr:(0x[0-9a-fA-F]+)" % TAGS_SYMBOL, line)
        if m:
            addr = int(m.group(1), 16)
    if addr is None:
        return None
    a9 = f.rom.arm9()
    base = u32(f.rom.data, 0x28)
    return [a9[u32(a9, addr - base + 4 * i) - base:u32(a9, addr - base + 4 * i) - base + 4] for i in range(7)]


# ---------------------------------------------------------------------------
# master/effect_file.bin (docs/formats/effect-file.md)
# ---------------------------------------------------------------------------
def effect_stats(data):
    """Data statistics only: no code reads the buffer after the load."""
    out = OrderedDict()
    out["size"] = len(data)
    if len(data) >= 4:
        w0 = u32(data, 0)
        out["word0"] = w0
        out["size_is_4_plus_ceil_word0_bits"] = len(data) == 4 + (w0 + 7) // 8
        bits = data[4:]
        out["set_bits_after_word0"] = sum(bin(b).count("1") for b in bits)
        out["clear_bits_after_word0"] = 8 * len(bits) - out["set_bits_after_word0"]
        if out["size_is_4_plus_ceil_word0_bits"]:
            pad = 8 * len(bits) - w0
            out["bits_past_word0_count"] = pad
            out["bits_past_word0_count_set"] = sum(1 for k in range(w0, 8 * len(bits)) if bits[k >> 3] >> (k & 7) & 1)
    out["byte_values"] = len(set(data))
    out["most_common"] = Counter(data).most_common(3)
    return out


# ---------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------
def cmd_fields(args):
    for title, table in FIELD_TABLES.items():
        print("== %s" % title)
        for off, size, name, ev in table:
            print("  +0x%02x %2d  %-58s %s" % (off, size, name, ev or "unread"))
    return 0


def cmd_list(args):
    M = Maps(fs())
    for i in range(M.count()):
        r = M.ctrl.records[i]
        m = M.map(i)
        tags = " ".join(t.decode().strip() for _, t, _, _ in m.sections)
        print("%2d id=%4d tex=%d pal=%d %2dx%-2d quads=%4d anims=%2d back=%2d clip=%d  %s%s" % (
            i, r["map_id"], M.ctrl.texture_index(i), r["palette_entries"], m.width, m.height,
            len(m.quads), len(m.anims), len(m.back), len(m.clip), tags,
            ("  ERR " + "; ".join(m.errors)) if m.errors else ""))
    return 0


def summary(M, i):
    r = dict(M.ctrl.records[i])
    r["pad"] = r["pad"].hex()
    m = M.map(i)
    bat, ind, bg, ig = m.draw_order()
    return OrderedDict([
        ("record", i), ("ctrl", r), ("texdata_entry", M.ctrl.texture_index(i)),
        ("plttdata_entries", [M.ctrl.palette_index(i, v) for v in range(max(1, r["palette_entries"]))]),
        ("size", len(m.data)), ("sections", [(t.decode(), o, s) for _, t, o, s in m.sections]),
        ("tiles", [m.width, m.height]), ("quads", len(m.quads)),
        ("batched_groups", bg), ("individual_groups", ig),
        ("tex", m.texdesc), ("pltt", m.paldesc),
        ("anims", [dict((k, v) for k, v in a.items() if k not in ("records", "pad9")) for a in m.anims]),
        ("back", m.back), ("clip", m.clip), ("errors", m.errors)])


def cmd_info(args):
    if not args:
        print("usage: ffta2map.py info N")
        return 2
    M = Maps(fs())
    print(json.dumps(summary(M, int(args[0], 0)), indent=1, default=str))
    return 0


def put(path, data):
    d = os.path.dirname(path)
    if d and not os.path.isdir(d):
        os.makedirs(d)
    if os.path.exists(path) and os.path.getsize(path) == len(data):
        with open(path, "rb") as fh:
            if fh.read() == data:
                return False
    with open(path, "wb") as fh:
        fh.write(data)
    return True


def render(M, i):
    """[(relative name, bytes)]: map JSON, texture PNG and map PNG per
    palette variant."""
    m = M.map(i)
    tex = M.texture(i)
    out = []
    full = summary(M, i)
    full["quad_records"] = m.quads
    full["cells"] = m.cells
    full["anim_records"] = [a["records"] for a in m.anims]
    out.append(("json/map%02d.json" % i, (json.dumps(full, indent=1, default=str) + "\n").encode()))
    if not m.texdesc or not m.paldesc:
        return out
    width = m.texdesc[0]["width"]
    p256 = [pd for pd in m.paldesc if pd["format"] == 4] or m.paldesc[:1]
    for v, pals in enumerate(M.palettes(i)):
        pal = ffta2png.palette(pals, p256[0]["offset"], 256)
        out.append(("png/map%02d_tex_v%d.png" % (i, v), texture_png(tex, width, 4, pal)))
        img = map_png(m, tex, pals)
        if img:
            out.append(("png/map%02d_v%d.png" % (i, v), img))
    return out


def cmd_dump(args):
    outdir = args[0] if args else OUTDIR
    M = Maps(fs())
    wrote = kept = 0
    for i in range(M.count()):
        for rel, data in render(M, i):
            if put(os.path.join(outdir, rel), data):
                wrote += 1
            else:
                kept += 1
    print("%s: %d files written, %d unchanged" % (outdir, wrote, kept))
    return 0


def cmd_effect(args):
    f = fs()
    d = f.rom.read(EFFECT_PATH)
    for k, v in effect_stats(d).items():
        print("%s: %s" % (k, v))
    print("loader: FileEntry_LoadIndicesAndResetSlots (src/main/FileEntry.c:151-156) into gFileEntryEffectTableBuffer")
    print("readers after the load: none (docs/formats/effect-file.md lists the evidence)")
    return 0


def check(f, out=sys.stdout):
    fails = []
    tot = Counter()
    M = Maps(f)
    ctrl = M.ctrl
    tags = rom_tags(f)
    if tags != TAGS:
        fails.append("gMapResourceSectionTags in the ROM: %r" % (tags,))
    fails += ctrl.errors
    n = M.count()
    if n != M.mapdata.count():
        fails.append("MapCtrl has %d records, MapData.dat %d entries" % (n, M.mapdata.count()))
    if ctrl.texture_index(n) != M.texdata.count():
        fails.append("MapCtrl texture entries sum %d, TexData.dat has %d" % (ctrl.texture_index(n), M.texdata.count()))
    if sum(r["palette_entries"] for r in ctrl.records) != M.paldata.count():
        fails.append("MapCtrl palette entries sum %d, PlttData.dat has %d" % (
            sum(r["palette_entries"] for r in ctrl.records), M.paldata.count()))
    if ctrl.cover.total() != len(ctrl.data):
        fails.append("MapCtrl.bin bytes accounted %d of %d" % (ctrl.cover.total(), len(ctrl.data)))
    cov = Cover()
    secs = Counter()
    layouts = Counter()
    flagbits = Counter()
    stat = Counter()
    unread_values = {}
    tbytes = pbytes = 0
    for i in range(n):
        rec = ctrl.records[i]
        try:
            m = M.map(i)
            tex = M.texture(i)
            pals = M.palettes(i)
        except Exception as ex:
            fails.append("map %d: %s" % (i, ex))
            continue
        tot["maps"] += 1
        tot["mapdata_bytes"] += len(m.data)
        for e in m.errors:
            fails.append("map %d: %s" % (i, e))
        if m.cover.total() != len(m.data):
            fails.append("map %d: bytes accounted %d of %d" % (i, m.cover.total(), len(m.data)))
        cov.merge(m.cover)
        layouts[" ".join(t.decode().strip() for _, t, _, _ in m.sections)] += 1
        for slot, t, o, s in m.sections:
            secs[t.decode().strip()] += 1
        # transfers: TexData/PlttData entries equal the MapCtrl byte counts
        tbytes += len(tex)
        if len(tex) != rec["texture_bytes"]:
            fails.append("map %d: TexData entry %d bytes, MapCtrl transfers %d" % (i, len(tex), rec["texture_bytes"]))
        if rec["texture_bytes"] > TEXTURE_VRAM_LIMIT:
            # not checked by the loader (MapResourceLoad.c:196-205); only
            # Map_GetUnusedTextureMemoryRange.c:9 subtracts it from the limit
            stat["textures_over_0x2a000"] += 1
        for v, p in enumerate(pals):
            pbytes += len(p)
            if len(p) != rec["palette_bytes"]:
                fails.append("map %d variant %d: PlttData %d bytes, MapCtrl transfers %d" % (i, v, len(p), rec["palette_bytes"]))
        if rec["palette_bytes"] > PALETTE_VRAM_LIMIT:
            fails.append("map %d: palette %d bytes over the VRAM range" % (i, rec["palette_bytes"]))
        if rec["pad"].strip(b"\0"):
            stat["ctrl_pad_nonzero"] += 1
        # TEX descriptors: power-of-two sizes, decodable formats, data inside the texture
        for k, t in enumerate(m.texdesc):
            stat["tex_format_%s" % FORMATS.get(t["format"], t["format"])] += 1
            if t["width"] != t["width_field"] or t["height"] != t["height_field"]:
                fails.append("map %d TEX %d: size %dx%d not a power of two >= 8" % (i, k, t["width_field"], t["height_field"]))
            if t["format"] not in BITS_PER_TEXEL:
                fails.append("map %d TEX %d: format %d" % (i, k, t["format"]))
                continue
            if t["width"] * t["height"] * BITS_PER_TEXEL[t["format"]] // 8 < len(tex) - t["offset"]:
                stat["tex_data_beyond_descriptor"] += 1
            if t["offset"] or t["b5"] or t["u16_6"]:
                stat["tex_nonzero_offset_or_unread"] += 1
        # PLTT descriptors: offset + colours fit every variant file
        for k, p in enumerate(m.paldesc):
            stat["pltt_format_%s" % FORMATS.get(p["format"], p["format"])] += 1
            nc = PALETTE_COLORS.get(p["format"])
            if nc is None:
                fails.append("map %d PLTT %d: format %d" % (i, k, p["format"]))
                continue
            for v, pd in enumerate(pals):
                if p["offset"] + 2 * nc > len(pd):
                    fails.append("map %d PLTT %d: 0x%x + %d colours past variant %d (%d bytes)" % (
                        i, k, p["offset"], nc, v, len(pd)))
            if p["b1"]:
                stat["pltt_byte1_nonzero"] += 1
        # quads
        rows = len(tex) // m.texdesc[0]["width"] if m.texdesc else 0
        bat, ind, bg, ig = m.draw_order()
        desc = m.drawn_descriptors()
        tot["quads"] += len(m.quads)
        tot["quads_batched"] += len(bat)
        tot["quads_individual"] += len(ind)
        if len(bg) > 8:
            fails.append("map %d: %d translation z groups (the sort keeps 8)" % (i, len(bg)))
        if len(ig) > 8:
            fails.append("map %d: %d palette groups (the sort keeps 8)" % (i, len(ig)))
        stat["max_batched_groups"] = max(stat["max_batched_groups"], len(bg))
        stat["max_individual_groups"] = max(stat["max_individual_groups"], len(ig))
        for q in m.quads:
            if q["tex"] >= len(m.texdesc) or q["pal"] >= len(m.paldesc):
                fails.append("map %d quad %d: descriptor %d/%d out of range" % (i, q["index"], q["tex"], q["pal"]))
                continue
            bt, bp = desc[q["index"]]
            if (bt, bp) != (q["tex"], q["pal"]):
                stat["quads_own_indices_not_bound"] += 1
                if m.texdesc[bt] != m.texdesc[q["tex"]] or m.paldesc[bp] != m.paldesc[q["pal"]]:
                    stat["quads_own_descriptor_contents_not_bound"] += 1
            if m.texdesc[q["tex"]]["format"] != m.paldesc[q["pal"]]["format"]:
                stat["quads_tex_pltt_format_differ"] += 1
            if q["vis"] >= 0x40:
                fails.append("map %d quad %d: visibility bit %d >= 64 (Map_SetQuadGroupVisible.c range)" % (i, q["index"], q["vis"]))
            if q["zmode"] > 3:
                fails.append("map %d quad %d: depth mode %d" % (i, q["index"], q["zmode"]))
            (ax, ay), (bx, by), (cx, cy), (dx_, dy_) = q["xy"]
            (au, av), (bu, bv), (cu, cv), (du, dv) = q["uv"]
            if (bx, dy_, dx_, by) == (ax, ay, cx, cy) and (bu, dv, du, bv) == (au, av, cu, cv):
                stat["quads_axis_aligned"] += 1
            if cx - ax == cu - au and cy - ay == cv - av:
                stat["quads_texel_per_unit"] += 1
            if not (0 <= au and cu <= m.texdesc[0]["width"] and 0 <= av and cv <= rows):
                stat["quads_uv_outside_loaded_rows"] += 1
            if q["u16_30"]:
                stat["quad_u16_30_nonzero"] += 1
            if q["u16_3a"]:
                stat["quad_u16_3a_nonzero"] += 1
            if any(q["vertex_u16"]):
                stat["quad_vertex_u16_nonzero"] += 1
            if len(set(q["z"])) != 1:
                stat["quad_z_differs"] += 1
            if q["f38_rest"]:
                stat["quad_f38_bits9_15_nonzero"] += 1
        # cells
        for c in m.cells:
            for b in range(32):
                if c["flags"] >> b & 1:
                    flagbits[b] += 1
            for k in ("b1", "b3", "u16_a"):
                if c[k]:
                    stat["cell_%s_nonzero" % k] += 1
            if c["b2"] & 0xc3:
                stat["cell_b2_bits_0_1_6_7_nonzero"] += 1
        tot["cells"] += len(m.cells)
        # animations: quad indices and every frame rectangle inside the texture
        for a in m.anims:
            tot["anims"] += 1
            tot["anim_records"] += len(a["records"])
            if a["stride"] != 4 + 4 * a["frames"]:
                stat["anim_stride_not_4_plus_4n"] += 1
            if a["flags"] & ~3:
                stat["anim_flag_bits_above_1"] += 1
            for r in a["records"]:
                if r["quad"] >= len(m.quads):
                    fails.append("map %d anim %d: quad %d >= %d" % (i, a["index"], r["quad"], len(m.quads)))
                    continue
                q = m.quads[r["quad"]]
                du_, dv_ = q["uv"][2][0] - q["uv"][0][0], q["uv"][2][1] - q["uv"][0][1]
                for (fu, fv) in r["frames"]:
                    tot["anim_frames"] += 1
                    if not (0 <= fu and fu + du_ <= m.texdesc[0]["width"] and 0 <= fv and fv + dv_ <= rows):
                        stat["anim_frames_outside_loaded_rows"] += 1
                if r["u16_2"]:
                    stat["anim_record_u16_2_nonzero"] += 1
        for b in m.back:
            tot["back_records"] += 1
            if b[5]:
                stat["back_byte7_nonzero"] += 1
        for c in m.clip:
            tot["clip_rects"] += 1
            if c[0] > c[2] or c[1] > c[3]:
                stat["clip_rect_inverted"] += 1
    # effect_file.bin: no reader; statistics only
    eff = effect_stats(f.rom.read(EFFECT_PATH))

    w = out.write
    w("maps: %d (MapCtrl records = MapData entries = %d; TexData %d, PlttData %d entries)\n" % (
        tot["maps"], M.mapdata.count(), M.texdata.count(), M.paldata.count()))
    w("section tags from the ROM: %s\n" % " ".join(t.decode() for t in (tags or [])))
    w("section layouts: %s\n" % "; ".join("%s x%d" % kv for kv in sorted(layouts.items())))
    w("sections: %s\n" % " ".join("%s:%d" % kv for kv in sorted(secs.items())))
    w("MapCtrl.bin: %d bytes, read %d, unread %d\n" % (len(ctrl.data), ctrl.cover.c["read"], ctrl.cover.c["unread"]))
    w("MapData bytes: %d = read %d + unread %d + overwritten %d + gap %d\n" % (
        tot["mapdata_bytes"], cov.c["read"], cov.c["unread"], cov.c["overwritten"], cov.c["gap"]))
    w("unread MapData bytes by field: %s\n" % "; ".join("%s %d" % kv for kv in sorted(cov.unread.items()) if kv[1]))
    w("TexData bytes %d, PlttData bytes %d: every entry equals its MapCtrl transfer count\n" % (tbytes, pbytes))
    w("quads: %d (batched %d, individual %d); cells %d; animations %d, records %d, frames %d; BACK records %d; CLIP rects %d\n" % (
        tot["quads"], tot["quads_batched"], tot["quads_individual"], tot["cells"], tot["anims"],
        tot["anim_records"], tot["anim_frames"], tot["back_records"], tot["clip_rects"]))
    w("cell flag bits set (bit:cells): %s\n" % " ".join("%d:%d" % kv for kv in sorted(flagbits.items())))
    for k in ZERO_STATS:
        stat[k] += 0
    w("statistics: %s\n" % " ".join("%s=%s" % kv for kv in sorted(stat.items())))
    w("effect_file.bin: %s\n" % " ".join("%s=%s" % kv for kv in eff.items() if kv[0] != "most_common"))
    for x in fails:
        w("FAIL %s\n" % x)
    w("%s: %d failing\n" % ("FAIL" if fails else "OK", len(fails)))
    return len(fails)


ZERO_STATS = ["quads_own_indices_not_bound", "quads_own_descriptor_contents_not_bound",
              "quads_tex_pltt_format_differ", "quads_uv_outside_loaded_rows",
              "anim_frames_outside_loaded_rows", "anim_stride_not_4_plus_4n", "anim_flag_bits_above_1",
              "anim_record_u16_2_nonzero", "textures_over_0x2a000", "tex_data_beyond_descriptor",
              "tex_nonzero_offset_or_unread", "pltt_byte1_nonzero", "quad_u16_3a_nonzero",
              "quad_vertex_u16_nonzero", "quad_z_differs", "quad_f38_bits9_15_nonzero",
              "cell_b3_nonzero", "cell_u16_a_nonzero", "back_byte7_nonzero", "clip_rect_inverted",
              "ctrl_pad_nonzero"]


def cmd_check(args):
    return 1 if check(fs()) else 0


def main(argv):
    cmds = {"list": cmd_list, "info": cmd_info, "fields": cmd_fields, "dump": cmd_dump,
            "effect": cmd_effect, "check": cmd_check}
    if not argv or argv[0] not in cmds:
        print(__doc__)
        return 0 if not argv or argv[0] in ("-h", "--help") else 2
    return cmds[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
