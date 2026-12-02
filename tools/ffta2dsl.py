#!/usr/bin/env python3
"""FFTA2 UI layout files (menu/dsl_bin/LANG/NAME_dsl.bin).

Mirrors the matched readers; docs/formats/dsl.md gives the field tables
with the src file:line of every read.

  file       u8[4] (written at run time, not read as a magic), u16 layout
             count (UiResource_FindLayoutById.c:21), count x {u16 offset,
             u16 layout id} (:13-17), u16 texture-name table offset
             (UiResource_GetTextureNameCount.c:6-8), the layouts, the name
             table (u8 count, then u8 length + NUL-terminated name,
             UiResource_GetTextureNameEntry.c:18-26), zero pad to 4.
  layout     12-byte header (include/ui_element.h:92-101), then elementCount
             element descriptors packed by kind: 1 callback/group 0x14,
             2 image 0x18, 3 text 0x10, 4 child list 0x18
             (UiElementRuntime.c:184-198, :246-256).
  image      texture = name-table index (0xff none), rect index into that
             UI texture's rectangles, palette, colour indices, flip and
             corner-colour bits (UiImage_InitFromDescriptor.c:24-40,
             UiImage_DrawQuad.c:65-105).

Library (tools/ on sys.path):

  f = ffta2dsl.DslFile(data)          # .layouts {id: Layout}, .texture_names
  ffta2dsl.dsl_names(fs)              # [(name, [ref per language])]

CLI:

  ffta2dsl.py list  ROM                          # every dsl file: layouts, element counts
  ffta2dsl.py dump  ROM NAME [LAYOUT] [--lang L] # elements as rows (LAYOUT hex or decimal)
  ffta2dsl.py check ROM                          # parse every file in every language
  ffta2dsl.py png   ROM NAME LAYOUT OUT.png [--lang L] [--hide ID,ID..] [--screen]
                                                 # draw the image elements with their UI textures

PNGs contain game graphics; write them under build/ only.
"""

import os
import struct
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402
import ffta2sprite  # noqa: E402

DSL_FMT = "menu/dsl_bin/%s/%s_dsl.bin"     # gMenuDslLocalizedPathFmt (UiDslArchivePathFormat.c:1-2)
MENU_COLOR_PATH = "menu/dst_bin/menu_color.bin"   # gMenuColorPath (UiMenuColorAndItemIconPaths.c:10-11)
LANGS = ffta2sprite.LANGS

# Descriptor and runtime sizes by kind (UiElementRuntime.c:184-214).
DESCRIPTOR_SIZE = {1: 0x14, 2: 0x18, 3: 0x10, 4: 0x18}
KIND_NAME = {1: "group", 2: "image", 3: "text", 4: "list"}
NO_TEXTURE = 0xFF        # UiResource_ResolveTexture.c:5
NO_PARENT = 0xFFFF

# Hardware format -> palette bank bytes (UiTextureCacheStorage.c:277-289).
PALETTE_STRIDE = {2: 8, 3: 0x20, 4: 0x200, 1: 0x40, 6: 0x10}

# Two code tokens resolve to the same 88 files: a pc.idx hash collision
# (docs/formats/archive.md). The loader passes World_gra
# (gWorldMapWorldGraLayoutName, ov003/WorldMap_Init.c:158).
ALIASES = {"DELGANTUA": "World_gra"}


class FormatError(ffta2fs.FormatError):
    pass


class Element(object):
    def __init__(self, data, off, index):
        (self.id, self.parent, self.index, self.kind, self.flags, self.unk_07,
         self.x, self.y, self.w, self.h) = struct.unpack_from("<HHBBBBhhhh", data, off)
        self.offset = off
        if self.kind not in DESCRIPTOR_SIZE:
            raise FormatError("element %d at 0x%x: kind %d" % (index, off, self.kind))
        self.size = DESCRIPTOR_SIZE[self.kind]
        self.pos = index
        if self.kind == 1:
            self.match_count, self.number_mode, self.digit_rect_base = struct.unpack_from("<BBh", data, off + 16)
        elif self.kind == 2:
            (self.color1, self.color2, self.palette_plus_one, self.draw_flags, self.texture,
             self.rect, self.opacity, self.default_palette) = struct.unpack_from("<8B", data, off + 16)
        elif self.kind == 4:
            (self.cell_layout, self.rows, self.cols, self.track_color,
             self.thumb_color) = struct.unpack_from("<5B", data, off + 16)
            self.list_tail = data[off + 21:off + 24]
        self.span = 0

    @property
    def palette(self):
        """UiImage_InitFromDescriptor.c:29-34."""
        return self.default_palette if self.palette_plus_one == 0 else self.palette_plus_one - 1

    def row(self, names):
        par = "-" if self.parent == NO_PARENT else "0x%02x" % self.parent
        s = "[%2d] id 0x%02x parent %-4s %-5s flags %02x  x %4d y %4d  w %3d h %3d" % (
            self.pos, self.id, par, KIND_NAME[self.kind], self.flags, self.x, self.y, self.w, self.h)
        if self.unk_07:
            s += "  b7 %d" % self.unk_07
        if self.kind == 1:
            s += "  span %d (match %d)" % (self.span, self.match_count)
            if self.number_mode == 1:
                s += "  number: digit rect base %d" % self.digit_rect_base
        elif self.kind == 2:
            tex = "none" if self.texture == NO_TEXTURE else (
                names[self.texture] if self.texture < len(names) else "?%d" % self.texture)
            s += "  tex %s rect %d pal %d" % (tex, self.rect, self.palette)
            if self.draw_flags & 3:
                s += " flip%s%s" % ("H" if self.draw_flags & 1 else "", "V" if self.draw_flags & 2 else "")
            if self.color1 or self.color2 or (self.draw_flags >> 2) & 3:
                s += " colour %d,%d mode %d" % (self.color1, self.color2, (self.draw_flags >> 2) & 3)
            if (self.draw_flags >> 4) & 3:
                s += " wave %d" % ((self.draw_flags >> 4) & 3)
        elif self.kind == 3:
            align = (self.flags >> 2) & 3
            if align:
                s += "  align %s" % {1: "right", 2: "centre"}.get(align, str(align))
            if self.flags & 2:
                s += "  glyph-pass"
        elif self.kind == 4:
            s += "  cell layout 0x%x rows %d cols %d scrollbar %s colours %d,%d tail %s" % (
                self.cell_layout, self.rows, self.cols, "on" if self.flags & 0x20 else "off",
                self.track_color, self.thumb_color, self.list_tail.hex())
        return s


class Layout(object):
    def __init__(self, data, off, table_index, layout_id):
        if off + 12 > len(data):
            raise FormatError("layout 0x%x at 0x%x past the end" % (layout_id, off))
        (self.count, self.b1, self.b2, self.b3, self.origin_x, self.origin_y,
         self.width, self.height) = struct.unpack_from("<BBBBhhHH", data, off)
        self.offset, self.table_index, self.id = off, table_index, layout_id
        self.elements = []
        o = off + 12
        for i in range(self.count):
            if o + 16 > len(data):
                raise FormatError("layout 0x%x element %d past the end" % (layout_id, i))
            e = Element(data, o, i)
            self.elements.append(e)
            o += e.size
        self.end = o
        if o > len(data):
            raise FormatError("layout 0x%x ends past the file" % layout_id)
        for i, e in enumerate(self.elements):
            if e.kind == 1:
                e.span = self.span(i)

    def span(self, i):
        """UiElement_GetAssociatedRecordSpan.c:12-33, with a bound the
        game's loop lacks."""
        g = self.elements[i]
        matched, s = 0, i + 1
        while matched < g.match_count:
            if s >= len(self.elements):
                raise FormatError("layout 0x%x element %d: span runs past the layout" % (self.id, i))
            f = self.elements[s]
            if f.parent == g.id:
                matched += 1
                if f.kind == 1:
                    s += self.span(s)
            s += 1
        return s - (i + 1)

    def by_id(self, eid):
        for e in self.elements:     # UiElement_FindById.c:9-12
            if e.id == eid:
                return e
        return None


class DslFile(object):
    def __init__(self, data):
        if len(data) < 8:
            raise FormatError("dsl: %d bytes" % len(data))
        self.data = data
        self.layout_count = struct.unpack_from("<H", data, 4)[0]
        self.table = [struct.unpack_from("<HH", data, 6 + 4 * i) for i in range(self.layout_count)]
        self.names_offset = struct.unpack_from("<H", data, 6 + 4 * self.layout_count)[0]
        self.layouts = {}
        self.order = []
        for i, (off, lid) in enumerate(self.table):
            lay = Layout(data, off, i, lid)
            if lid not in self.layouts:      # the first match wins (UiResource_FindLayoutById.c:16-18)
                self.layouts[lid] = lay
            self.order.append(lay)
        self.texture_names = []
        self.names_end = self.names_offset
        if self.names_offset:
            n = data[self.names_offset]
            o = self.names_offset + 1
            for i in range(n):
                ln = data[o]
                raw = data[o + 1:o + 1 + ln]
                self.texture_names.append(raw.split(b"\0")[0].decode("ascii"))
                o += 1 + ln
            self.names_end = o

    def regions(self):
        """[(start, end, what)] in file order."""
        r = [(0, 6 + 4 * self.layout_count + 2, "header")]
        r += [(l.offset, l.end, "layout 0x%x" % l.id) for l in self.order]
        if self.names_offset:
            r.append((self.names_offset, self.names_end, "names"))
        return sorted(r)

    def problems(self):
        """Gaps, overlaps and leftover bytes; tail = 0-3 zero bytes to a
        4-byte boundary."""
        out, pos = [], 0
        for a, b, what in self.regions():
            if a != pos:
                out.append("%s at 0x%x, expected 0x%x" % (what, a, pos))
            pos = max(pos, b)
        tail = self.data[pos:]
        if len(tail) > 3 or any(tail) or len(self.data) % 4:
            out.append("tail 0x%x..0x%x: %s" % (pos, len(self.data), tail[:16].hex()))
        return out


# ------------------------------------------------------------ the ROM


def dsl_names(fs):
    """[(name, [FileRef us, de, es, fr])]: code tokens whose four language
    paths all resolve to files with the bytes "DSL\\0", aliases dropped."""
    _, tokens = fs.code_strings()
    out = []
    for t in sorted(tokens):
        if t in ALIASES:
            continue
        refs = []
        for lang in LANGS:
            r = fs.pc.resolve(DSL_FMT % (lang, t))
            if r is None or fs.pc.entry_bytes(r)[:4] != b"DSL\0":
                break
            refs.append(r)
        else:
            out.append((t, refs))
    return out


def load(fs, name, lang="us"):
    return DslFile(fs.read(DSL_FMT % (lang, name)))


_textures = {}


def texture(fs, name, lang="us"):
    """The UI texture NAME as UiTexture_GetOrLoad finds it (localized path
    for the 20 gUiTextureLocalizedResourceNames, else shared;
    UiTexture_GetOrLoad.c:24-29), or None."""
    key = (id(fs), name, lang)
    if key not in _textures:
        local = name in ffta2sprite.dst_local_names(fs)
        path = ffta2sprite.DST_LOCAL_FMT % (lang, name) if local else ffta2sprite.DST_SHARED_FMT % name
        r = fs.pc.resolve(path)
        _textures[key] = ffta2sprite.ui_texture_fit(fs.pc.entry_bytes(r)) if r is not None else None
    return _textures[key]


def menu_colors(fs):
    d = fs.read(MENU_COLOR_PATH)
    return [struct.unpack_from("<H", d, 2 * i)[0] for i in range(len(d) // 2)]


# -------------------------------------------------------------- drawing


def rgb5(c):
    return c & 31, (c >> 5) & 31, (c >> 10) & 31


class Canvas(object):
    def __init__(self, x0, y0, w, h):
        self.x0, self.y0, self.w, self.h = x0, y0, w, h
        self.px = bytearray(w * h * 4)

    def put(self, x, y, r, g, b, a):
        x -= self.x0
        y -= self.y0
        if a == 0 or not (0 <= x < self.w and 0 <= y < self.h):
            return
        q = (y * self.w + x) * 4
        if a >= 255:
            self.px[q:q + 4] = bytes((r, g, b, 255))
            return
        ia = 255 - a
        old = self.px[q:q + 4]
        self.px[q:q + 4] = bytes(((r * a + old[0] * ia) // 255, (g * a + old[1] * ia) // 255,
                                  (b * a + old[2] * ia) // 255, max(a, old[3])))


def texel(t, u, v, pal_off, ncol):
    """(r, g, b, a) of texel (u, v); colour 0 transparent for the indexed
    formats (UiImage_DrawQuad.c:110-117: imageColorZeroOpaque is 0 at build)."""
    u = min(max(u, 0), t.width - 1)
    v = min(max(v, 0), t.height - 1)
    i = v * t.width + u
    d = t.data
    if t.hw == 2:
        b = (d[t.texel_offset + i // 4] >> ((i % 4) * 2)) & 3
    elif t.hw == 3:
        b = (d[t.texel_offset + i // 2] >> ((i % 2) * 4)) & 15
    else:
        b = d[t.texel_offset + i]
    if t.hw == 1:
        idx, a = b & 31, (b >> 5) * 255 // 7
    elif t.hw == 6:
        idx, a = b & 7, (b >> 3) * 255 // 31
    else:
        idx, a = b, (0 if b == 0 else 255)
    o = pal_off + 2 * idx
    c = struct.unpack_from("<H", d, o)[0] if idx < ncol and o + 2 <= len(d) else 0x7C1F
    r, g, bl = rgb5(c)
    return r, g, bl, a


def draw_image(fs, canvas, e, names, colors, dx, dy, lang):
    """UiImage_DrawQuad.c:65-178: the texture rect is stretched over the
    element's width x height; drawFlags bit 0/1 mirror U/V; the vertex
    colours (menu_color.bin) modulate the texels."""
    if e.w <= 0 or e.h <= 0:
        return
    t = None
    if e.texture != NO_TEXTURE and e.texture < len(names):
        t = texture(fs, names[e.texture], lang)

    def col(i):
        return rgb5(colors[i]) if 0 <= i < len(colors) else (0, 0, 0)   # UiColor_Get.c:5-6
    c1, c2 = col(e.color1), col(e.color2)
    mode = (e.draw_flags >> 2) & 3
    if t is not None:
        rx, ry, rw, rh = t.rects[min(max(e.rect, 0), len(t.rects) - 1)]    # UiTexture_GetRect.c:9-17
        flip_h = e.draw_flags & 1 and rw > 1      # cleared for 1-pixel rects (UiImage_InitFromDescriptor.c:49-55)
        flip_v = e.draw_flags & 2 and rh > 1
        stride = PALETTE_STRIDE.get(t.hw, 0)
        pal_off = t.palette_offset + e.palette * stride
        ncol = stride // 2
    for j in range(e.h):
        for i in range(e.w):
            if mode == 1:      # top colour 1, bottom colour 2 (UiImage_DrawQuad.c:150-152)
                f = j / max(e.h - 1, 1)
                vc = [int(c1[k] + (c2[k] - c1[k]) * f) for k in range(3)]
            elif mode == 2:    # left colour 1, right colour 2 (:154-157)
                f = i / max(e.w - 1, 1)
                vc = [int(c1[k] + (c2[k] - c1[k]) * f) for k in range(3)]
            else:
                vc = c1
            if t is None:
                r, g, b, a = vc[0], vc[1], vc[2], 255
            else:
                s = (i + 0.5) * rw / e.w
                u = int(rx + rw - 0.5 - s) if flip_h else int(rx + s)
                s = (j + 0.5) * rh / e.h
                v = int(ry + rh - 0.5 - s) if flip_v else int(ry + s)
                r, g, b, a = texel(t, u, v, pal_off, ncol)
                r, g, b = r * vc[0] // 31, g * vc[1] // 31, b * vc[2] // 31
            canvas.put(dx + e.x + i, dy + e.y + j, (r * 255 + 15) // 31, (g * 255 + 15) // 31,
                       (b * 255 + 15) // 31, a)


def hidden_set(lay, hide):
    """Element positions hidden by --hide: the element and, for a group,
    its span (UiElement_SetVisibleWithChildren.c:8-17)."""
    out = set()
    for i, e in enumerate(lay.elements):
        if e.id in hide:
            out.add(i)
            out.update(range(i + 1, i + 1 + e.span))
    return out


def draw_layout(fs, f, lid, lang="us", hide=(), screen=False):
    """(w, h, rgba, (x0, y0)): image elements in array order (the draw
    order, UiElementRuntime.c:420-468), each at its descriptor x, y (the
    object sits at the layout origin, so element x - origin + origin);
    a kind-4 list draws its cell layout rows x cols times, cell (r, c)
    offset by (c * cell width, r * cell height) (UiList_DrawItems.c:64-79)."""
    lay = f.layouts[lid]
    colors = menu_colors(fs)
    jobs = []

    def collect(layout, dx, dy, depth):
        hid = hidden_set(layout, hide)
        for i, e in enumerate(layout.elements):
            if i in hid or not (e.flags & 1):
                continue
            if e.kind == 2:
                jobs.append((e, dx, dy))
            elif e.kind == 4 and depth < 4 and e.cell_layout in f.layouts:
                cell = f.layouts[e.cell_layout]
                for r in range(e.rows):
                    for c in range(e.cols):
                        collect(cell, dx + c * cell.width, dy + r * cell.height, depth + 1)
    collect(lay, 0, 0, 0)
    if screen:
        x0, y0, x1, y1 = 0, 0, 256, 192
    else:
        xs = [0] + [e.x + dx for e, dx, dy in jobs]
        ys = [0] + [e.y + dy for e, dx, dy in jobs]
        xe = [256] + [e.x + dx + max(e.w, 0) for e, dx, dy in jobs]
        ye = [192] + [e.y + dy + max(e.h, 0) for e, dx, dy in jobs]
        x0, y0, x1, y1 = min(xs), min(ys), max(xe), max(ye)
    cv = Canvas(x0, y0, x1 - x0, y1 - y0)
    for e, dx, dy in jobs:
        draw_image(fs, cv, e, f.texture_names, colors, dx, dy, lang)
    return cv.w, cv.h, bytes(cv.px), (x0, y0)


# ---------------------------------------------------------------- check


def check(fs, out=sys.stdout):
    st, fails = Counter(), []
    names = dsl_names(fs)
    seen = set()
    for name, refs in names:
        for lang, ref in zip(LANGS, refs):
            seen.add(ref.id)
            what = "%s/%s" % (lang, name)
            try:
                f = DslFile(fs.pc.entry_bytes(ref))
            except FormatError as ex:
                fails.append("%s: %s" % (what, ex))
                continue
            st["files"] += 1
            st["bytes"] += len(f.data)
            for p in f.problems():
                fails.append("%s: %s" % (what, p))
            if len(f.layouts) != len(f.order):
                fails.append("%s: duplicate layout ids" % what)
            if f.texture_names and any(texture(fs, n, lang) is None for n in f.texture_names):
                fails.append("%s: a texture name does not resolve to a UI texture" % what)
            for lay in f.order:
                st["layouts"] += 1
                if lay.b1 != lay.table_index or lay.b2 != (lay.id & 0xFF) or lay.b3 != 0:
                    st["header bytes 1-3 not (table index, id, 0)"] += 1
                ids = set()
                for e in lay.elements:
                    st["kind %d" % e.kind] += 1
                    if e.pos != e.index:
                        fails.append("%s layout 0x%x: element %d holds index %d" % (what, lay.id, e.pos, e.index))
                    if e.id in ids:
                        fails.append("%s layout 0x%x: duplicate id 0x%x" % (what, lay.id, e.id))
                    ids.add(e.id)
                    st["flags 0x%02x" % e.flags] += 1
                    if e.unk_07:
                        st["byte 7 = %d" % e.unk_07] += 1
                    if e.kind == 4:
                        if e.cell_layout not in f.layouts:
                            fails.append("%s layout 0x%x: list cell layout 0x%x missing" % (what, lay.id, e.cell_layout))
                        st["list tail %s" % e.list_tail.hex()] += 1
                    if e.kind == 2:
                        if e.texture == NO_TEXTURE:
                            st["images without texture"] += 1
                            continue
                        if e.texture >= len(f.texture_names):
                            fails.append("%s layout 0x%x id 0x%x: texture %d of %d" % (
                                what, lay.id, e.id, e.texture, len(f.texture_names)))
                            continue
                        t = texture(fs, f.texture_names[e.texture], lang)
                        if t is None:
                            continue
                        if e.rect >= len(t.rects):
                            st["image rect index clamped"] += 1
                        stride = PALETTE_STRIDE.get(t.hw, 0)
                        if (e.palette + 1) * stride > t.palette_bytes:
                            st["image palette past the texture's palette bytes"] += 1
                        if e.opacity != 0x1F:
                            st["image opacity weight != 0x1f"] += 1
                for e in lay.elements:
                    if e.parent != NO_PARENT and e.parent not in ids:
                        owners = [x for l2 in f.order for x in l2.elements
                                  if x.kind == 4 and x.cell_layout == lay.id and x.id == e.parent]
                        st["parent = owning list element" if owners else "parent not in layout"] += 1
    for r in fs.pc.entries():
        if r.id not in seen and fs.pc.entry_bytes(r)[:4] == b"DSL\0":
            fails.append("pc file %s starts with DSL\\0 and has no name" % r.id)
    out.write("dsl: %d names x %d languages = %d files, %d bytes, no gaps or leftovers;\n"
              "  %d layouts, %d group / %d image / %d text / %d list elements\n" % (
                  len(names), len(LANGS), st["files"], st["bytes"], st["layouts"],
                  st["kind 1"], st["kind 2"], st["kind 3"], st["kind 4"]))
    for k in ("header bytes 1-3 not (table index, id, 0)", "image rect index clamped",
              "image palette past the texture's palette bytes", "image opacity weight != 0x1f",
              "parent not in layout"):
        out.write("  %s: %d\n" % (k, st[k]))
    for k in sorted(st):
        if k.startswith(("flags", "byte 7", "list tail", "images", "parent =")):
            out.write("  %s: %d\n" % (k, st[k]))
    for m in fails:
        out.write("FAIL %s\n" % m)
    out.write("%d failures\n" % len(fails))
    return fails


# ------------------------------------------------------------------ CLI


def parse_id(s):
    return int(s, 16) if s.lower().startswith("0x") else int(s)


def _opts(argv):
    pos, opt = [], {"lang": "us", "hide": set(), "screen": False}
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--lang":
            opt["lang"] = argv[i + 1]
            i += 2
        elif a == "--hide":
            opt["hide"] = set(parse_id(x) for x in argv[i + 1].split(",") if x)
            i += 2
        elif a == "--screen":
            opt["screen"] = True
            i += 1
        else:
            pos.append(a)
            i += 1
    return pos, opt


def dump_layout(f, lay, out=sys.stdout):
    out.write("layout 0x%x (table %d, file 0x%x): %d elements, origin %d,%d, size %dx%d, bytes 1-3 %d %d %d\n" % (
        lay.id, lay.table_index, lay.offset, lay.count, lay.origin_x, lay.origin_y,
        lay.width, lay.height, lay.b1, lay.b2, lay.b3))
    for e in lay.elements:
        out.write("  " + e.row(f.texture_names) + "\n")


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if len(argv) < 2 or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0 if argv and argv[0] in ("-h", "--help") else 2
    cmd = argv[0]
    pos, opt = _opts(argv[1:])
    fs = ffta2fs.open_rom(pos[0])
    if cmd == "check":
        return 1 if check(fs) else 0
    if cmd == "list":
        for name, refs in dsl_names(fs):
            f = DslFile(fs.pc.entry_bytes(refs[0]))
            sizes = sorted(set(len(fs.pc.entry_bytes(r)) for r in refs))
            print("%-13s %5s bytes  %2d layouts  textures %s" % (
                name, "/".join(str(s) for s in sizes), len(f.order), ",".join(f.texture_names) or "-"))
            print("    " + " ".join("%x:%d" % (l.id, l.count) for l in f.order))
        return 0
    if cmd == "dump":
        f = load(fs, pos[1], opt["lang"])
        print("%s (%s): %d layouts, names at 0x%x: %s" % (
            pos[1], opt["lang"], len(f.order), f.names_offset,
            " ".join("%d=%s" % (i, n) for i, n in enumerate(f.texture_names))))
        lays = [f.layouts[parse_id(pos[2])]] if len(pos) > 2 else f.order
        for lay in lays:
            dump_layout(f, lay)
        return 0
    if cmd == "png":
        f = load(fs, pos[1], opt["lang"])
        w, h, px, (x0, y0) = draw_layout(fs, f, parse_id(pos[2]), opt["lang"], opt["hide"], opt["screen"])
        with open(pos[3], "wb") as fh:
            fh.write(ffta2sprite.png_rgba(w, h, px))
        print("%s: %dx%d, screen (0,0) at pixel (%d,%d)" % (pos[3], w, h, -x0, -y0))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main())
