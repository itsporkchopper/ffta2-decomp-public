#!/usr/bin/env python3
"""Expected values for the C DSL reader (port/ui/dsl.c), from
tools/ffta2dsl.py. port/tests/dsl_test.sh runs it.

    python3 tools/native/dsl_oracle.py ROM OUT/

Writes into OUT/ (game data: keep it under build/) dsl.txt, one line per
fact, and the RGBA files it names (W x H x 4 bytes, R G B A, premultiplied):

  file NAME LAYOUTS TEXTURES        menu/dsl_bin/us/NAME_dsl.bin
  name NAME K TEXNAME               texture-name entry K
  layout NAME ID TABLE COUNT OX OY W H
  el NAME LAYOUT POS id parent index kind flags x y w h match number_mode
     digit_rect_base span color1 color2 palette draw_flags texture rect
     opacity cell_layout rows cols track thumb
                                    every element of the layout, fields of
                                    other kinds 0
  pix NAME LAYOUT ID W H FILE       the element alone as dsl_draw_image
                                    draws it at its top-left

Pixels come from ffta2dsl.draw_image, the drawing `ffta2dsl.py png` does,
with one change so they equal the port's: ffta2dsl expands 5-bit channels
as (c * 255 + 15) // 31, the port as the DS outputs them (port/ui/canvas.c
ui_rgb555: c << 3 | c >> 3). The canvas below inverts the first and applies
the second, then premultiplies as art_oracle.py does. Each element is drawn
alone on a clear canvas, so ffta2dsl's blending never runs; A3I5 frame
pieces (s_win_sys_2, shop_win) keep their partial alpha.
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import ffta2dsl as D  # noqa: E402
import ffta2fs  # noqa: E402

LANG = "us"
NAME = "shop_menu"
LAYOUTS = [2, 3, 5, 0x19]
# (layout, element id): the four list headers, tab art of both variants,
# stretched and mirrored frame pieces, an untextured colour bar, a
# mirrored arrow (wave mode, not applied), images tinted by vertex colour 2
# (one stretched, one mirrored) and the quantity editor's caps.
PIXELS = [(3, 0x3b), (3, 0x38), (3, 0x39), (3, 0x3a), (3, 0x04), (3, 0x06), (3, 0x08), (3, 0x3e),
          (2, 0x0f), (2, 0x10), (2, 0x12), (2, 0x25), (2, 0x09), (2, 0x03),
          (2, 0x05), (2, 0x06), (2, 0x07),
          (0x19, 0x01), (0x19, 0x03), (0x19, 0x1d), (0x19, 0x25)]

EXPAND = {(c * 255 + 15) // 31: c for c in range(32)}


def ds8(c5):
    return c5 << 3 | c5 >> 3


class ElementCanvas(object):
    """ffta2dsl.Canvas.put's interface over a W x H premultiplied buffer."""

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = bytearray(w * h * 4)

    def put(self, x, y, r, g, b, a):
        if a == 0 or not (0 <= x < self.w and 0 <= y < self.h):
            return
        q = (y * self.w + x) * 4
        self.px[q:q + 4] = bytes([(ds8(EXPAND[c]) * a + 127) // 255 for c in (r, g, b)] + [a])


def fields(e):
    v = [e.id, e.parent, e.index, e.kind, e.flags, e.x, e.y, e.w, e.h]
    if e.kind == 1:
        v += [e.match_count, e.number_mode, e.digit_rect_base, e.span]
    else:
        v += [0, 0, 0, 0]
    if e.kind == 2:
        v += [e.color1, e.color2, e.palette, e.draw_flags, e.texture, e.rect, e.opacity]
    else:
        v += [0] * 7
    if e.kind == 4:
        v += [e.cell_layout, e.rows, e.cols, e.track_color, e.thumb_color]
    else:
        v += [0] * 5
    return v


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    fs = ffta2fs.open_rom(argv[1])
    out = argv[2]
    os.makedirs(out, exist_ok=True)
    f = D.load(fs, NAME, LANG)
    colors = D.menu_colors(fs)
    lines = ["file %s %d %d" % (NAME, len(f.order), len(f.texture_names))]
    for k, n in enumerate(f.texture_names):
        lines.append("name %s %d %s" % (NAME, k, n))
    for lid in LAYOUTS:
        lay = f.layouts[lid]
        lines.append("layout %s %d %d %d %d %d %d %d" % (
            NAME, lid, lay.table_index, lay.count, lay.origin_x, lay.origin_y, lay.width, lay.height))
        for e in lay.elements:
            lines.append("el %s %d %d %s" % (NAME, lid, e.pos, " ".join(str(v) for v in fields(e))))
    for lid, eid in PIXELS:
        e = f.layouts[lid].by_id(eid)
        cv = ElementCanvas(e.w, e.h)
        D.draw_image(fs, cv, e, f.texture_names, colors, -e.x, -e.y, LANG)
        fn = "%s_%x_%x.rgba" % (NAME, lid, eid)
        with open(os.path.join(out, fn), "wb") as fh:
            fh.write(bytes(cv.px))
        lines.append("pix %s %d %d %d %d %s" % (NAME, lid, eid, e.w, e.h, fn))
    with open(os.path.join(out, "dsl.txt"), "w") as fh:
        fh.write("\n".join(lines) + "\n")
    print("dsl_oracle: %d lines, %d images" % (len(lines), len(PIXELS)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
