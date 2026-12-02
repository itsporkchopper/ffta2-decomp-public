#!/usr/bin/env python3
"""Expected values for the kit's unit sprites (port/kit/kit_sprite.c), from
tools/ffta2sprite.py. port/tests/kit_sprite_test.sh runs it.

    python3 tools/native/kit_sprite_oracle.py ROM OUT/

Writes OUT/sprite.txt (game-derived hashes and numbers: keep it under
build/), one line per item:

  table ROWS SLOTS               anim table rows (sets) and animation ids per row
  set R FORMAT PALBYTES NPAL PALSHA FRAMES ANIMS LAYERS
                                 set R: format code of its first animation in
                                 key order, palette blob bytes, palettes, SHA-1
                                 of every palette's colours as RGBA, frames,
                                 animation ids with a layer, layers
  frame R G W H AX AY NPIECES SHA
                                 frame G assembled as ffta2sprite.frame_image
                                 (palette offset 0), origin AX, AY in it, SHA-1
                                 of its premultiplied RGBA bytes
  layer R A B L COUNT ALPHA FORMAT LENGTH LOOPSHA ONCESHA
                                 animation A, bank B, layer L: command count,
                                 alpha reduction, format, sum of durations,
                                 SHA-1 of the per-tick states (below) looping
                                 and once
  unit template|type I SPRITE ESPRITE PAL EPAL
  unitart template|type I FACE EFACE TOP ETOP
                                 sysdata table 0 / 1 record I: properties
                                 0x53, 0x55, 0x57, 0x58

Pixels are ffta2sprite.frame_image with the two changes the port makes
(tools/native/art_oracle.py): colours through port/ui/canvas.c ui_rgb555
(c << 3 | c >> 3) and channels premultiplied as (c * a + 127) // 255. The
pixels are assembled here with lookup tables for speed; every 61st frame is
also built with ffta2sprite.frame_image itself and must agree.

The tick states come from a literal step-by-step reading of
SpriteAnimLayer_Update (src/main/SpriteAnimLayer_Update.c:70-104, :165,
:169, :224) with every load instant, independent of the closed form in
kit_sprite.c. Tick t is the state after t + 1 updates; each tick adds
u16 command index, u16 frame (0xffff none), u8 palette index, u8 shown
(frame loaded and inside the table, op != 6, flag bit 0, alpha reduction
under 30) to the hash. Ticks: 2 * LENGTH + 3 looping, LENGTH + 3 once.
"""

import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import ffta2fs  # noqa: E402
import ffta2sprite as S  # noqa: E402

SYSDATA_IDX, SYSDATA_PAK = "system/rom/sysdata_rom.idx", "system/rom/sysdata.pak"
CROSS_CHECK_EVERY = 61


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


def channel_tables(s, g):
    """Four 256-byte translate tables (R, G, B, A, premultiplied) for the
    palette and format frame_image uses for frame G (texel_rgba)."""
    pi, fmt = s.frame_palette(g)
    hw, zero = S.TEXTURE_FORMAT.get(fmt, (1, False))
    ncol = {1: 32, 6: 8, 4: 128}[hw]
    pal = S.palette_rgb(s.palettes, pi * 16, ncol)
    tabs = [bytearray(256) for _ in range(4)]
    for b in range(256):
        px = premultiply(S.texel_rgba(b, hw, pal, zero))
        for k in range(4):
            tabs[k][b] = px[k]
    return [bytes(t) for t in tabs]


def frame_pixels(s, g):
    """(w, h, ax, ay, rgba) of frame G, premultiplied."""
    f = s.frames.frames[g]
    if not f.pieces:
        return 1, 1, 0, 0, b"\0\0\0\0"
    tex = s.texels(g)[0]
    tabs = channel_tables(s, g)
    x0 = min(p.x for p in f.pieces)
    y0 = min(p.y for p in f.pieces)
    w = max(p.x + p.w for p in f.pieces) - x0
    h = max(p.y + p.h for p in f.pieces) - y0
    img = bytearray(w * h * 4)
    o = 0
    for p in f.pieces:
        n = p.w * p.h
        seg = tex[o:o + n]
        seg += bytes(n - len(seg))
        o += n
        piece = bytearray(4 * n)
        for k in range(4):
            piece[k::4] = seg.translate(tabs[k])
        for yy in range(p.h):
            q = ((p.y - y0 + yy) * w + (p.x - x0)) * 4
            img[q:q + 4 * p.w] = piece[yy * 4 * p.w:(yy + 1) * 4 * p.w]
    return w, h, -x0, -y0, bytes(img)


def simulate(a, loop, ticks, nframes):
    """SpriteAnimLayer_Update step by step (see the module docstring)."""
    cmds = a.commands
    n = len(cmds)
    cur_idx = nxt = elapsed = duration = 0
    cur = None            # currentCommand (zeroed at create)
    loaded = None         # loadedGraphicsId 0xffff (SpriteAnim_Create.c)
    pal = 0               # paletteIndex (zeroed)
    out = bytearray()
    for _ in range(ticks):
        again, guard = True, 0
        while again:
            again = False
            guard += 1
            if guard > n + 2:
                raise ValueError("zero-length looping layer")
            result = 0
            if elapsed < duration:                           # :70
                cmd = cur if (cur is not None and loaded is not None) else cur_idx
            else:
                cmd = nxt                                    # :76
            cur = cmd
            elapsed += 1                                     # :83
            if elapsed >= duration:
                elapsed = duration                           # :84
            if duration == 0 or not (duration > elapsed):    # :85-87
                if not loop and n <= cur_idx + 1:            # :89-90
                    result |= 2
                cur_idx = nxt                                # :92
                cmd = cur = nxt                              # :93
                d = cmds[cmd].duration
                elapsed = d if result & 2 else 0             # :95
                duration = d
                nxt += 1                                     # :97
                if not (n > nxt):                            # :98
                    nxt = 0 if loop else n - 1               # :99-104
            c = cmds[cmd]
            if c.op == S.OP_FRAME:
                loaded = c.graphics                          # :165
            if c.op in (S.OP_FRAME, S.OP_PALETTE):
                pal = c.palette                              # :169
            if duration == 0 and (loop or not result & 2):   # :224
                again = True
        c = cmds[cur]
        shown = (loaded is not None and loaded < nframes and c.op != S.OP_HIDE and (c.flags & 1)
                 and 31 - a.alpha > 1)
        out += struct.pack("<HHBB", cur, 0xFFFF if loaded is None else loaded, pal, 1 if shown else 0)
    return hashlib.sha1(bytes(out)).hexdigest()


def main(argv):
    if len(argv) != 3:
        sys.stderr.write(__doc__)
        return 2
    with open(argv[1], "rb") as f:
        fs = ffta2fs.GameFS(f.read())
    out = argv[2]
    if not os.path.isdir(out):
        os.makedirs(out)
    table = S.AnimTable(fs.read(S.ANIM_TABLE_PATH))
    lines = ["table %d %d" % (table.rows, table.anims)]
    sst_pak = fs.pak(S.SST_IDX, S.SST_PAK)
    cg_pak = fs.pak(S.CG_IDX, S.CG_PAK)
    nframes = nlayers = checked = 0
    for r in range(table.rows):
        s = S.SpriteSet(fs, r, sst_pak, cg_pak)
        keys = sorted(s.anims)
        fmt = s.anims[keys[0]].format if keys else 0
        pbytes = S.PALETTE_BYTES.get(fmt, 0x40)
        npal = max(1, len(s.palettes) // pbytes)
        ncol = pbytes // 2 if fmt != 2 else 128
        h = hashlib.sha1()
        for p in range(npal):
            for (cr, cg, cb) in S.palette_rgb(s.palettes, p * pbytes, ncol):
                h.update(bytes((cr, cg, cb, 255)))
        ids = sorted(set(k >> 8 for k in keys))
        lines.append("set %d %d %d %d %s %d %d %d" % (r, fmt, len(s.palettes), npal, h.hexdigest(),
                                                      len(s.frames.frames), len(ids), len(keys)))
        for f in s.frames.frames:
            w, hh, ax, ay, px = frame_pixels(s, f.index)
            if nframes % CROSS_CHECK_EVERY == 0:
                rw, rh, ref = S.frame_image(s, f.index)
                if (rw, rh) != (w, hh) or premultiply(ref) != px:
                    raise SystemExit("set %d frame %d: fast assembly differs from ffta2sprite.frame_image" % (r, f.index))
                checked += 1
            nframes += 1
            lines.append("frame %d %d %d %d %d %d %d %s" % (r, f.index, w, hh, ax, ay, len(f.pieces),
                                                         hashlib.sha1(px).hexdigest()))
        nf = len(s.frames.frames)
        for k in keys:
            a = s.anims[k]
            ln = sum(c.duration for c in a.commands)
            if a.commands:
                loop = simulate(a, True, 2 * ln + 3, nf) if ln else "-"
                once = simulate(a, False, ln + 3, nf)
            else:
                loop = once = "-"
            nlayers += 1
            lines.append("layer %d %d %d %d %d %d %d %d %s %s" % (r, a.anim, a.bank, a.layer, a.count, a.alpha,
                                                                a.format, ln, loop, once))
    sys_pak = fs.pak(SYSDATA_IDX, SYSDATA_PAK)
    for kind, n, stride, fields in (("template", 0, 28, (6, 0xa, 0xe, 0xf)), ("type", 1, 72, (4, 8, 0xc, 0xd))):
        d = sys_pak.read(n)
        for i in range(len(d) // stride):
            o = i * stride
            lines.append("unit %s %d %d %d %d %d" % (kind, i, struct.unpack_from("<H", d, o + fields[0])[0],
                                                     struct.unpack_from("<H", d, o + fields[1])[0],
                                                     d[o + fields[2]], d[o + fields[3]]))
            # face ids (properties 0x4f, 0x50) and menu picture ids (0xb3, 0xb4)
            po, to = (2, 0x18) if n == 0 else (0, 0x3f)
            lines.append("unitart %s %d %d %d %d %d" % (kind, i, struct.unpack_from("<H", d, o + po)[0],
                                                        struct.unpack_from("<H", d, o + po + 2)[0],
                                                        d[o + to], d[o + to + 1]))
    with open(os.path.join(out, "sprite.txt"), "w") as f:
        f.write("\n".join(lines) + "\n")
    print("%s: %d sets, %d frames (%d cross-checked with frame_image), %d layers"
          % (out, table.rows, nframes, checked, nlayers))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
