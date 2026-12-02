#!/usr/bin/env python3
"""Expected values for the C display-instance module (port/kit/kit_display.c),
from tools/ffta2obn.py (parsing) and an independent reading of the game's
traversal. port/tests/kit_display_test.sh runs it.

    python3 tools/native/kit_display_oracle.py ROM OUT.txt [LANG...]

Writes OUT.txt (game-derived numbers and hashes only: keep it under
build/), one record per line, fields separated by single spaces. Floats
are written as the hex of their float32 bits.

  lang L...                       the languages covered (default us de)
  file PATH SIZE SHA1             the bytes ffta2fs gives for PATH
  pair EBN OBN                    the pairing ffta2obn.named_files reads
                                  from the ARM9 (loaders cited there)
  obn PATH COUNT TEXOFF TEXSIZE PALOFF PALSIZE
  ent PATH I SEL COLOURS PALOFF TEXOFF NRECTS X0 Y0 W H SHA1
                                  entry I as ffta2obn.entry_image draws
                                  it, colours through the DS output path
                                  (port/ui/canvas.c ui_rgb555) and
                                  premultiplied (c * a + 127) // 255
  ebn PATH RECORDS DURATION NODES TICKS
                                  TICKS: updates of the request window's
                                  clock (+= 0.016666668f,
                                  UiWindow_HandleResourceRequestDisplayMessage.c:97)
                                  until it reaches DURATION (:82)
  clock PATH TICK TIME            that clock after TICK updates, clamped
                                  to DURATION (:102)
  node PATH ORDER ID PARENT KEYFRAMES LASTTIME WRAP
                                  the runtime tree in build order
                                  (Graphics_BuildDisplayInstanceTree.c);
                                  KEYFRAMES is the +0x34 chain length,
                                  LASTTIME the largest keyframe time on it,
                                  WRAP the node record's bits 23-24
  eval PATH VARIANT TIME ID START END FACTOR ENTRY TX TY TZ PX PY SX SY ROT
       VCOL ALPHA MODE STRENGTH ER EG EB M0..M11
                                  node ID at TIME (Graphics_TraverseAnimatedDisplayNodes.c,
                                  every node's runtime state as built:
                                  alpha 31, control bits 1, no offsets);
                                  fx12 values as the code keeps them,
                                  START/END record indices (END -1 when
                                  START is used alone), ALPHA the drawn
                                  alpha (:296-311), M the node matrix
                                  (:281-304) under an identity parent
  pal PATH VARIANT TIME ID C0,C1,...
                                  the node's recomputed palette (:313-370)
                                  when the traversal recomputes it

The evaluation below is written from the source lines cited, not from the
C file, so the test compares two readings of the code.
"""

import hashlib
import math
import os
import struct
import sys

TOOLS = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, TOOLS)
import ffta2fs  # noqa: E402
import ffta2obn as O  # noqa: E402
import ffta2png  # noqa: E402

NONE16 = 0xFFFF
STEP = 0.016666668  # UiWindow_HandleResourceRequestDisplayMessage.c:97


def ds_rgb(c):
    """port/ui/canvas.c ui_rgb555."""
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    return tuple(v << 3 | v >> 3 for v in (r, g, b))


ffta2png.bgr555_rgb = ds_rgb    # ffta2png.palette looks it up at call time


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def fbits(x):
    return "%08x" % struct.unpack("<I", struct.pack("<f", x))[0]


def premultiply(rgba):
    out = bytearray(rgba)
    for i in range(0, len(out), 4):
        a = out[i + 3]
        for k in range(3):
            out[i + k] = (out[i + k] * a + 127) // 255
    return bytes(out)


def cdiv(a, b):
    """C integer division (truncates toward zero)."""
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b > 0) else -q


def fx(e):
    """FX(e) (Graphics_TraverseAnimatedDisplayNodes.c:94), float32 steps."""
    m = f32(4096.0 * e)
    v = f32(0.5 + m) if e > 0.0 else f32(m - 0.5)
    return int(v)


def fxm(a, b):
    return (a * b + 0x800) >> 12


def fx_div(a, b):
    """FX_Div: 64/32 divide of a << 32 (FX_DivAsync.c), rounded to fx12
    (FX_GetDivResult.c: (v + 0x80000) >> 20)."""
    return (cdiv(a << 32, b) + 0x80000) >> 20


def concat(a, b):
    """MTX_Concat43.c: a x b, sums >> 12, translation row plus b's."""
    r = [0] * 12
    for i in range(3):
        for j in range(3):
            r[3 * i + j] = (a[3 * i] * b[j] + a[3 * i + 1] * b[3 + j] + a[3 * i + 2] * b[6 + j]) >> 12
    for j in range(3):
        r[9 + j] = b[9 + j] + ((a[9] * b[j] + a[10] * b[3 + j] + a[11] * b[6 + j]) >> 12)
    return r


def ident():
    return [0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0]


class Rec(object):
    pass


def records(data):
    arr = struct.unpack_from("<H", data, 2)[0] * 16
    n = (len(data) - arr) // 0x3C
    out = []
    for i in range(n):
        o = arr + 0x3C * i
        r = Rec()
        r.w0 = struct.unpack_from("<I", data, o)[0]
        r.sx, r.sy = struct.unpack_from("<ff", data, o + 4)
        r.tx, r.ty, r.tz, r.px, r.py, r.vid = struct.unpack_from("<hhhhhh", data, o + 0xC)
        r.rot = struct.unpack_from("<f", data, o + 0x1C)[0]
        r.entry = struct.unpack_from("<I", data, o + 0x20)[0]
        r.vcol, r.pcol = struct.unpack_from("<HH", data, o + 0x24)
        r.time = struct.unpack_from("<f", data, o + 0x28)[0]
        r.child, r.sibling, r.nextk, r.nextv = [struct.unpack_from("<H", data, o + k)[0] for k in (0x2C, 0x30, 0x34, 0x38)]
        r.strength, r.mode, r.alpha = r.w0 & 31, r.w0 >> 5 & 15, r.w0 >> 9 & 31
        r.index = i
        out.append(r)
    return out


def tree(recs):
    """[(id, parent id or -1)] in Graphics_BuildDisplayInstanceTree order:
    a node, its children, then its next sibling."""
    out = []

    def build(i, parent):
        while i != NONE16:
            out.append((i, parent))
            if recs[i].child != NONE16:
                build(recs[i].child, i)
            i = recs[i].sibling
    build(0, -1)
    return out


def chain(recs, i):
    out = []
    while i != NONE16:
        out.append(recs[i])
        i = recs[i].nextk
    return out


def variant_of(recs, k, variant):
    """:184-190: the first record of K's +0x38 chain with VARIANT, else K."""
    v = k
    while True:
        if v is None:
            return k
        if v.vid == variant:
            return v
        v = recs[v.nextv] if v.nextv != NONE16 else None


def gray_level(c):
    """Color_GetWeightedGrayLevel.c with Color_Bgr555ToFx32.c."""
    r, g, b = (c & 31) << 12, (c >> 5 & 31) << 12, (c >> 10 & 31) << 12
    w = fxm(b, 0x1D5) + (fxm(r, 0x4C8) + fxm(g, 0x963))
    lvl = (w & -0x1000) + (0 if w < 0x800 else 0x1000)
    lvl = ((lvl << 4) & 0xFFFFFFFF) >> 16
    return min(lvl, 31)


def effect_palette(src, mode, strength, er, eg, eb):
    """:321-369 for each colour."""
    out = []
    for c in src:
        r, g, b = c & 31, c >> 5 & 31, c >> 10 & 31
        if mode == 1:
            r += cdiv(fxm(er, strength) >> 12, 31)
            g += cdiv(fxm(eg, strength) >> 12, 31)
            b += cdiv(fxm(eb, strength) >> 12, 31)
        elif mode == 2:
            r -= cdiv(fxm(er, strength) >> 12, 31)
            g -= cdiv(fxm(eg, strength) >> 12, 31)
            b -= cdiv(fxm(eb, strength) >> 12, 31)
        elif mode == 3:
            r = cdiv(r * (fxm(er, strength) >> 12), 31)
            g = cdiv(g * (fxm(eg, strength) >> 12), 31)
            b = cdiv(b * (fxm(eb, strength) >> 12), 31)
        elif mode == 4:
            gl = gray_level((er >> 12) | (eg >> 12) << 5 | (eb >> 12) << 10)
            r += cdiv(strength * (cdiv(gl * (er >> 12), 31) - r), 31)
            g += cdiv(strength * (cdiv(gl * (eg >> 12), 31) - g), 31)
            b += cdiv(strength * (cdiv(gl * (eb >> 12), 31) - b), 31)
        r, g, b = [min(max(v, 0), 31) for v in (r, g, b)]
        out.append(r | g << 5 | b << 10)
    return out


def evaluate(recs, duration, sincos, obn, t, variant):
    """Every node at clock T: {id: (values, palette or None)}."""
    out = {}

    def node_eval(i, parent_m, inherited):
        root = recs[i]
        et = t
        if root.w0 >> 24 & 1 and et > duration:                       # :151-157
            et = f32(math.fmod(t, duration))
        if root.w0 >> 23 & 1:                                         # :158-182
            mx = 0.0
            for k in chain(recs, i):
                v = k
                while True:
                    if v is None or v.vid == variant:
                        if not (mx >= k.time):
                            mx = k.time
                        break
                    v = recs[v.nextv] if v.nextv != NONE16 else None
            if mx == 0.0:
                et = 0.0
            elif et > mx:
                et = f32(math.fmod(et, mx))
        start = None
        cur = root
        while True:                                                   # :183-197
            var = variant_of(recs, cur, variant)
            if var.time < et and cur.nextk != NONE16:
                start = var
                cur = recs[cur.nextk]
                continue
            if var.time == et or start is None:
                start = var
            break
        s = start
        rot = fx(s.rot)
        tx, ty, tz, px, py = [v << 12 for v in (s.tx, s.ty, s.tz, s.px, s.py)]
        sx, sy = fx(s.sx), fx(s.sy)
        vr, vg, vb = [(s.vcol >> k & 31) << 12 for k in (0, 5, 10)]
        alpha = (s.alpha * inherited // 31) << 12
        mode = s.mode
        strength = (s.strength if mode else 0) << 12
        er, eg, eb = [(s.pcol >> k & 31) << 12 for k in (0, 5, 10)]
        factor = -1
        end = -1
        if var is not s:                                              # :217-276
            end = var.index
            dt = f32(var.time - s.time)
            factor = fx(f32(f32(et - s.time) / dt)) if dt != 0.0 else 0x1000
            factor = min(max(factor, 0), 0x1000)
            nrot = fx(var.rot)
            na = var.alpha * inherited // 31
            nstr = var.strength if var.mode else 0
            tx += fxm((var.tx << 12) - tx, factor)
            ty += fxm((var.ty << 12) - ty, factor)
            tz += fxm((var.tz << 12) - tz, factor)
            px += fxm((var.px << 12) - px, factor)
            py += fxm((var.py << 12) - py, factor)
            sx += fxm(fx(var.sx) - sx, factor)
            sy += fxm(fx(var.sy) - sy, factor)
            vr += fxm(((var.vcol & 31) << 12) - vr, factor)
            vg += fxm(((var.vcol >> 5 & 31) << 12) - vg, factor)
            vb += fxm(((var.vcol >> 10 & 31) << 12) - vb, factor)
            er += fxm(((var.pcol & 31) << 12) - er, factor)
            eg += fxm(((var.pcol >> 5 & 31) << 12) - eg, factor)
            eb += fxm(((var.pcol >> 10 & 31) << 12) - eb, factor)
            alpha += fxm((na << 12) - alpha, factor)
            strength += fxm((nstr << 12) - strength, factor)
            if nrot - rot > 0xB4000:
                rot += 0x168000
            if nrot - rot < -0xB4000:
                rot -= 0x168000
            rot += fxm(nrot - rot, factor)
            if rot < 0:
                rot += 0x168000
            if rot > 0x168000:
                rot -= 0x168000
            if var.mode != mode:
                mode = 0
        # Runtime node as built: alpha 31, control bits 1, offsets 0
        # (Graphics_BuildDisplayInstanceTree.c:73-86).
        tm = ident()
        tm[9], tm[10], tm[11] = tx >> 12, ty >> 12, tz >> 12
        pm = ident()
        pm[9], pm[10] = px >> 12, py >> 12
        sm = ident()
        sm[0], sm[4] = sx, sy
        idx = (cdiv((rot >> 12) * 0xFFFF, 360) & 0xFFFF) >> 4         # :290-293
        sn, cs = sincos[idx]
        rm = [cs, sn, 0, -sn, cs, 0, 0, 0, 0x1000, 0, 0, 0]
        drawn_alpha = fx_div(fxm(31 << 12, alpha), 0x1F000)          # :296-300
        m = concat(concat(concat(concat(sm, pm), rm), tm), parent_m)  # :301-304
        entry = (s.entry + 0) & 0xFFFFFFFF
        ent = obn["ents"][entry] if entry < obn["count"] else None
        vcol = (vr >> 12) | (vg >> 12) << 5 | (vb >> 12) << 10
        vals = [s.index, end, factor, entry if ent is not None else -1, tx, ty, tz, px, py, sx, sy, rot,
                vcol, drawn_alpha >> 12, mode, strength, er, eg, eb] + m
        pal = None
        if has_buffer(recs, i, obn) and mode != 0 and ent is not None:   # :313
            base = obn["palette_offset"] + ent["palette"]
            src = [struct.unpack_from("<H", obn["data"], base + 2 * k)[0] for k in range(ent["colours"])]
            pal = effect_palette(src, mode, strength, er, eg, eb)
        out[i] = (vals, pal)
        if root.child != NONE16:                                      # :381-383
            walk(root.child, m, (drawn_alpha >> 12) & 0xFF)

    def walk(i, parent_m, inherited):                                 # :147, :384
        while i != NONE16:
            node_eval(i, parent_m, inherited)
            i = recs[i].sibling

    walk(0, ident(), 31)    # Graphics_TraverseDisplayInstance.c:12: alpha 0x1f
    return out


def has_buffer(recs, i, obn):
    """Graphics_BuildDisplayInstanceTree.c:50-83: a palette buffer when bit
    26 is clear and a keyframe or variant record with a palette mode names
    an entry with colours."""
    root = recs[i]
    if root.w0 >> 26 & 1:
        return False
    size = 0
    for k in chain(recs, i):
        v = k
        while v is not None:
            if v.mode != 0 and v.entry < obn["count"]:
                size = max(size, obn["ents"][v.entry]["colours"])
            v = recs[v.nextv] if v.nextv != NONE16 else None
    return size > 0


def clock_ticks(duration):
    t, n = 0.0, 0
    while not (t >= duration):
        t = f32(t + STEP)
        n += 1
    return n


def clock_at(duration, tick):
    t = 0.0
    for _ in range(tick):
        t = f32(t + STEP)
        if t >= duration:
            t = duration
    return t


def main(argv):
    if len(argv) < 2:
        sys.stderr.write(__doc__)
        return 2
    with open(argv[0], "rb") as f:
        fs = ffta2fs.GameFS(f.read())
    langs = argv[2:] or ["us", "de"]
    syms = O.symbol_addrs()
    a9 = fs.rom.arm9()
    base = struct.unpack_from("<I", fs.rom.data, 0x28)[0]
    tab = syms["gFxSinCosTable"] - base
    sincos = [struct.unpack_from("<hh", a9, tab + 4 * i) for i in range(4096)]
    files, _ = O.named_files(fs)
    lines = ["lang " + " ".join(langs)]
    obns = {}
    for path, kind, loader, pair, src in files:
        if path.split("/")[-2] not in langs:
            continue
        ref = fs.pc.resolve(path)
        data = fs.pc.entry_bytes(ref)
        lines.append("file %s %d %s" % (path, len(data), hashlib.sha1(data).hexdigest()))
        if kind == "ebn":
            lines.append("pair %s %s" % (path, pair))
            continue
        p = O.parse_obn(data)
        i = p.info
        lines.append("obn %s %d %d %d %d %d" % (path, i["entries"], i["texel_offset"], i["texel_size"],
                                                i["palette_offset"], i["palette_size"]))
        for k, e in enumerate(i["ents"]):
            if e["rects"]:
                w, h, rgba, x0, y0 = O.entry_image(data, p, e)
            else:
                w, h, rgba, x0, y0 = 0, 0, b"", 0, 0
            lines.append("ent %s %d %d %d %d %d %d %d %d %d %d %s" % (
                path, k, e["format"], e["colours"], e["palette"], e["texels"], len(e["rects"]),
                x0, y0, w, h, hashlib.sha1(premultiply(rgba)).hexdigest()))
        obns[path] = dict(i, data=data, count=i["entries"])
    for path, kind, loader, pair, src in files:
        if kind != "ebn" or path.split("/")[-2] not in langs:
            continue
        data = fs.pc.entry_bytes(fs.pc.resolve(path))
        recs = records(data)
        dur = struct.unpack_from("<f", data, 4)[0]
        nodes = tree(recs)
        ticks = clock_ticks(dur)
        lines.append("ebn %s %d %s %d %d" % (path, len(recs), fbits(dur), len(nodes), ticks))
        for tk in (0, 1, ticks // 2, ticks - 1, ticks, ticks + 5):
            lines.append("clock %s %d %s" % (path, tk, fbits(clock_at(dur, tk))))
        for order, (nid, parent) in enumerate(nodes):
            ch = chain(recs, nid)
            last = 0.0
            for k in ch:
                last = max(last, k.time)
            lines.append("node %s %d %d %d %d %s %d" % (path, order, nid, parent, len(ch), fbits(last),
                                                        recs[nid].w0 >> 23 & 3))
        # Times: every record time, midpoints between them, before the
        # first and past the last.
        ts = sorted(set(r.time for r in recs))
        times = list(ts)
        for a, b in zip(ts, ts[1:]):
            times.append(f32((a + b) / 2))
        times += [f32(ts[-1] + 0.25), f32(ts[0] - 0.05) if ts[0] > 0.05 else 0.0, f32(dur / 3)]
        variants = sorted(set(r.vid for r in recs))
        obn = obns[pair]
        for v in variants:
            for t in sorted(set(times)):
                res = evaluate(recs, dur, sincos, obn, t, v)
                for nid, _ in nodes:
                    vals, pal = res[nid]
                    lines.append("eval %s %d %s %d %s" % (path, v, fbits(t), nid, " ".join(str(x) for x in vals)))
                    if pal is not None:
                        lines.append("pal %s %d %s %d %s" % (path, v, fbits(t), nid,
                                                              ",".join("%04x" % c for c in pal)))
    with open(argv[1], "w") as f:
        f.write("\n".join(lines) + "\n")
    print("%d lines to %s" % (len(lines), argv[1]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
