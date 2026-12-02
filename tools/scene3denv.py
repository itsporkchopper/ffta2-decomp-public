#!/usr/bin/env python3
"""Disassembler for the Scene3D weather/backdrop environment command streams.

A map's BACK section (MapData.dat) selects a weather stream
map/background/Weather_%02d.bin and a backdrop stream Backdrop_%02d.bin
(Scene3D_UpdateWeatherAndBackdropState.c:51-76). A stream is u32 start
offset, u32 end offset, then commands: a u8 opcode whose length comes from
Scene3D_ReadEnvironmentCommand.c (parsed from the C on every run), a u8
operand byte and s16/u16 fields. Scene3D_ExecuteEnvironmentCommand.c runs
one command at a time; there are no jumps. docs/formats/scene3d-environment.md
documents the format.

    scene3denv.py opcodes          opcode -> length and handler line, from the C
    scene3denv.py list             every stream: name, evidence, maps that use it
    scene3denv.py dis NAME|ID      listing of one stream (path or pc.idx id)
    scene3denv.py dump             listings to build/scripts/scene3denv/
    scene3denv.py check            acceptance; exit 1 on any failure

Files are read through tools/ffta2fs.py. Listings contain game data and go
under build/ only.
"""

import os
import re
import struct
import sys
from collections import Counter, OrderedDict

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
SRC = os.path.join(ROOT, "src", "main")
READ_SRC = os.path.join(SRC, "Scene3D_ReadEnvironmentCommand.c")
EXEC_SRC = os.path.join(SRC, "Scene3D_ExecuteEnvironmentCommand.c")
OUTDIR = os.path.join(ROOT, "build", "scripts", "scene3denv")
HEADER = 8          # u32 start (Scene3D_InitEnvironmentCommandReader.c), u32 end (ReadEnvironmentCommand.c:9)

# Fields each handler reads (byte offsets in the command; the carrier is
# u8 opcode, u8 operandByte, s16/u16 h[7] from byte 2,
# include/scene3d_environment_command.h:13-20). Names follow the context fields
# the handler writes. Checked against the lengths by `check`.
FIELDS = {
    0: ("set_view_bounds", [(1, "u8", "position_mode"), (2, "s16", "min_x"), (4, "s16", "min_y"),
                            (6, "s16", "max_x"), (8, "s16", "max_y")]),
    1: ("load_weather_texture", [(1, "u8", "weather_id")]),
    2: ("set_byte39", [(1, "u8", "value")]),
    3: ("allocate", [(1, "u8", "elements"), (2, "u8", "motion_states"), (3, "u8", "bounds_groups")]),
    4: ("add_element", [(1, "u8", "element"), (2, "u8", "texture_rect"), (3, "u8", "bounds_group")]),
    5: ("set_position", [(1, "u8", "element"), (2, "s16", "x"), (4, "s16", "y")]),
    6: ("set_color", [(1, "u8", "element"), (2, "u16", "bgr555")]),
    7: ("set_vertex_colors", [(1, "u8", "element"), (2, "u16", "c0"), (4, "u16", "c1"),
                              (6, "u16", "c2"), (8, "u16", "c3")]),
    8: ("set_alpha", [(1, "u8", "element"), (2, "u8", "alpha")]),
    9: ("set_scale", [(1, "u8", "element"), (2, "s16", "scale_fx12")]),
    10: ("set_scale_xy", [(1, "u8", "element"), (2, "s16", "x_fx12"), (4, "s16", "y_fx12")]),
    11: ("set_motion", [(1, "u8", "element"), (2, "s16", "dx"), (4, "s16", "dy"), (6, "u16", "steps")]),
    12: ("set_scale_oscillation", [(1, "u8", "element"), (2, "s16", "a_fx12"), (4, "s16", "b_fx12"),
                                   (6, "u16", "period")]),
    13: ("set_scale_oscillation_xy", [(1, "u8", "element"), (2, "s16", "xa_fx12"), (4, "s16", "xb_fx12"),
                                      (6, "u16", "x_period"), (8, "s16", "ya_fx12"), (10, "s16", "yb_fx12"),
                                      (12, "u16", "y_period")]),
    14: ("set_group_depth", [(1, "u8", "bounds_group"), (2, "s16", "depth_percent")]),
    15: ("set_backdrop_bounds", [(2, "s16", "min_x"), (4, "s16", "min_y"), (6, "s16", "max_x"), (8, "s16", "max_y")]),
    16: ("add_gradient_stop", [(2, "u16", "position_fx12"), (4, "u16", "bgr555")]),
    17: ("set_vertex_origin_mode", [(1, "u8", "mode")]),
}
WIDTH = {"u8": 1, "s16": 2, "u16": 2}


def lengths():
    """opcode -> (length, line) from the switch in Scene3D_ReadEnvironmentCommand.c."""
    out = OrderedDict()
    for i, line in enumerate(open(READ_SRC), 1):
        m = re.match(r"\s*case\s+(\d+|0x[0-9a-fA-F]+)\s*:\s*n\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;", line)
        if m:
            out[int(m.group(1), 0)] = (int(m.group(2), 0), i)
    return out


def handler_lines():
    """opcode -> first line of its case in the second switch of
    Scene3D_ExecuteEnvironmentCommand.c."""
    lines = open(EXEC_SRC).read().split("\n")
    sw = [i for i, l in enumerate(lines) if re.search(r"switch\s*\(\s*command\.opcode\s*\)", l)]
    out = {}
    if len(sw) < 2:
        return out
    depth = 0
    for i in range(sw[1], len(lines)):
        l = lines[i]
        if depth == 1:
            for m in re.finditer(r"case\s+(\d+)\s*:", l):
                out.setdefault(int(m.group(1)), i + 1)
        depth += l.count("{") - l.count("}")
        if i > sw[1] and depth <= 0:
            break
    return out


def element_opcodes():
    """Opcodes whose element (operand byte) must exist (first switch)."""
    text = open(EXEC_SRC).read()
    m = re.search(r"switch\s*\(\s*command\.opcode\s*\)\s*\{(.*?)\}", text, re.S)
    return set(int(x) for x in re.findall(r"case\s+(\d+)\s*:", m.group(1))) if m else set()


class Stream(object):
    def __init__(self, data, name="?"):
        self.data, self.name = data, name
        self.errors = []
        self.cmds = []
        self.cover = Counter()

    def sweep(self, lens):
        d = self.data
        if len(d) < HEADER:
            self.errors.append("shorter than the header")
            return self
        start, end = struct.unpack_from("<II", d, 0)
        self.start, self.end = start, end
        self.cover["header"] = HEADER
        if not (HEADER <= start <= end <= len(d)):
            self.errors.append("bad start/end 0x%x/0x%x (size 0x%x)" % (start, end, len(d)))
            return self
        self.cover["before_start"] = start - HEADER
        pos = start
        while pos != end:
            op = d[pos]
            if op not in lens:
                self.errors.append("unknown opcode %d at 0x%x" % (op, pos))
                break
            n = lens[op][0]
            if pos + n > end:
                self.errors.append("opcode %d at 0x%x runs past the end" % (op, pos))
                break
            self.cmds.append((pos, op, d[pos:pos + n]))
            self.cover["commands"] += n
            pos += n
        self.cover["after_end"] = len(d) - end
        return self


def fmt_cmd(op, raw):
    name, fields = FIELDS.get(op, ("op%d" % op, []))
    parts = []
    for off, t, nm in fields:
        if off + WIDTH[t] > len(raw):
            continue
        v = raw[off] if t == "u8" else struct.unpack_from("<h" if t == "s16" else "<H", raw, off)[0]
        parts.append("%s=%s" % (nm, ("0x%04x" % v) if nm.startswith(("c", "bgr")) and t == "u16" else v))
    return name, " ".join(parts)


def unused_bytes(op, raw):
    used = set([0])
    for off, t, _ in FIELDS.get(op, ("", []))[1]:
        used.update(range(off, off + WIDTH[t]))
    return [i for i in range(len(raw)) if i not in used]


# ---------------------------------------------------------------------------
# Locating streams
# ---------------------------------------------------------------------------
FAMILIES = [("weather", "map/background/Weather_%02d.bin", 2),
            ("backdrop", "map/background/Backdrop_%02d.bin", 4)]


def fs():
    if TOOLS not in sys.path:
        sys.path.insert(0, TOOLS)
    import ffta2fs
    return ffta2fs.open_rom(os.environ.get("FFTA2_ROM") or os.path.join(ROOT, "baserom.nds"))


def back_selections(f):
    """{(family, id): [map entry]} from every BACK section of MapData.dat:
    sections are found as Map_InitializeResourceSectionsAndAnimations.c
    walks them (header +0x10 offset, +0x11 count, size at section +4); the
    tag BACK is gMapResourceSectionTags[5]; records are 8 bytes from +0xc
    with the count at +8 (Scene3D_InitializeEnvironmentContext.c:82-84),
    the weather id u16 at +2 and the backdrop id u16 at +4
    (Scene3D_UpdateWeatherAndBackdropState.c:53,65; 0xffff = none)."""
    pak = f.pak("map/rom/MapData.idx", "map/rom/MapData.dat")
    out = {}
    for n in range(pak.count()):
        try:
            m = pak.read(n)
        except Exception:
            continue
        if not m or len(m) < 0x12:
            continue
        cur = m[0x10]
        for _ in range(m[0x11]):
            if cur + 8 > len(m):
                break
            tag, size = m[cur:cur + 4], struct.unpack_from("<I", m, cur + 4)[0]
            if tag == b"BACK":
                for k in range(m[cur + 8]):
                    rec = m[cur + 0xc + 8 * k:cur + 0x14 + 8 * k]
                    for fam, _, off in FAMILIES:
                        v = struct.unpack_from("<H", rec, off)[0]
                        if v != 0xFFFF:
                            out.setdefault((fam, v), []).append(n)
            if size == 0:
                break
            cur += size
    return out


def streams(f=None):
    """[(name, evidence, ref, data, maps)]: every id a map selects
    ("map"), then every other %02d id of the two families whose path
    resolves to a different pc.idx entry ("family": the name is only a
    hash-bucket candidate)."""
    f = f or fs()
    sel = back_selections(f)
    out, seen = [], {}
    for fam, fmt, _ in FAMILIES:
        for i in range(100):
            path = fmt % i
            ref = f.pc.resolve(path)
            if ref is None:
                continue
            maps = sorted(set(sel.get((fam, i), [])))
            ev = "map" if maps else "family"
            if ref.id in seen:
                continue
            data = f.pc.entry_bytes(ref)
            if ev == "family" and not looks_like_stream(data):
                continue
            seen[ref.id] = path
            out.append((path, ev, ref, data, maps))
    missing = [(fam, i) for (fam, i) in sel if f.pc.resolve(dict((a, b) for a, b, _ in FAMILIES)[fam] % i) is None]
    return out, missing


def looks_like_stream(d):
    if len(d) < HEADER:
        return False
    a, b = struct.unpack_from("<II", d, 0)
    if a != HEADER or b > len(d) or b < a:
        return False
    s = Stream(d).sweep(lengths())
    return not s.errors


def listing(s, lens, hl):
    out = ["; %s  start=0x%x end=0x%x size=0x%x" % (s.name, s.start, s.end, len(s.data))]
    for pos, op, raw in s.cmds:
        name, args = fmt_cmd(op, raw)
        out.append("  %04x  %-26s %s" % (pos, name, args))
    if s.cover["after_end"]:
        out.append("; %d bytes after the end offset are never read" % s.cover["after_end"])
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------
def cmd_opcodes(args):
    lens, hl, el = lengths(), handler_lines(), element_opcodes()
    for op, (n, line) in lens.items():
        name, fields = FIELDS.get(op, ("?", []))
        print("%2d len %2d  %-26s read:Scene3D_ReadEnvironmentCommand.c:%d exec:Scene3D_ExecuteEnvironmentCommand.c:%s%s  %s" % (
            op, n, name, line, hl.get(op, "?"), "  needs element" if op in el else "",
            " ".join("[%d]%s %s" % fl for fl in fields)))
    return 0


def cmd_list(args):
    out, missing = streams()
    for path, ev, ref, data, maps in out:
        print("%-7s size=0x%04x %-36s %-6s maps=%s" % (ref.id, len(data), path, ev,
                                                       ",".join(map(str, maps)) or "-"))
    for fam, i in missing:
        print("map selection %s %d has no file" % (fam, i))
    return 0


def find(spec):
    out, _ = streams()
    for path, ev, ref, data, maps in out:
        if spec in (path, ref.id) or path.endswith("/" + spec):
            return path, data
    return None, None


def cmd_dis(args):
    if not args:
        print("usage: scene3denv.py dis NAME|ID")
        return 2
    path, data = find(args[0])
    if data is None:
        print("no stream %s" % args[0])
        return 1
    s = Stream(data, path).sweep(lengths())
    sys.stdout.write(listing(s, lengths(), handler_lines()))
    return 1 if s.errors else 0


def cmd_dump(args):
    os.makedirs(OUTDIR, exist_ok=True)
    lens, hl = lengths(), handler_lines()
    out, _ = streams()
    for path, ev, ref, data, maps in out:
        s = Stream(data, path).sweep(lens)
        open(os.path.join(OUTDIR, os.path.basename(path)[:-4] + ".txt"), "w").write(listing(s, lens, hl))
    print("wrote %d listings to %s" % (len(out), os.path.relpath(OUTDIR, ROOT)))
    return 0


def cmd_check(args):
    lens, hl = lengths(), handler_lines()
    fails = 0
    # the field table must stay inside each opcode's length
    for op, (name, fields) in FIELDS.items():
        if op not in lens:
            print("FAIL field table has opcode %d, the C has not" % op)
            fails += 1
            continue
        for off, t, nm in fields:
            if off + WIDTH[t] > lens[op][0]:
                print("FAIL opcode %d field %s beyond length %d" % (op, nm, lens[op][0]))
                fails += 1
    for op in lens:
        if op not in FIELDS or op not in hl:
            print("FAIL opcode %d has no field table entry or no handler case" % op)
            fails += 1
    out, missing = streams()
    tot = Counter()
    ops = Counter()
    unused = Counter()
    for path, ev, ref, data, maps in out:
        s = Stream(data, path).sweep(lens)
        tot["streams_" + ev] += 1
        tot["bytes"] += len(data)
        for k, v in s.cover.items():
            tot["bytes_" + k] += v
        tot["commands"] += len(s.cmds)
        for pos, op, raw in s.cmds:
            ops[op] += 1
            for i in unused_bytes(op, raw):
                # unread bytes are 0xff fill (byte 1 of 15/16: 0)
                if raw[i] == 0xFF or (i == 1 and raw[i] == 0):
                    tot["unread_fill"] += 1
                else:
                    unused[op] += 1
        if sum(s.cover.values()) != len(data):
            s.errors.append("bytes accounted %d of %d" % (sum(s.cover.values()), len(data)))
        if s.errors:
            fails += 1
            print("FAIL %s (%s): %s" % (path, ref.id, "; ".join(s.errors)))
    for fam, i in missing:
        fails += 1
        print("FAIL map selection %s %d has no file" % (fam, i))
    print("streams: %d named by a map's BACK record, %d by family only" % (tot["streams_map"], tot["streams_family"]))
    print("bytes: %d (header %d, before start %d, commands %d, after end %d)" % (
        tot["bytes"], tot["bytes_header"], tot["bytes_before_start"], tot["bytes_commands"], tot["bytes_after_end"]))
    print("commands: %d; per opcode: %s" % (tot["commands"], " ".join("%d:%d" % kv for kv in sorted(ops.items()))))
    print("unread command bytes: %d fill (0xff, or 0 in byte 1); other values: %s" % (
        tot["unread_fill"], " ".join("%d:%d" % kv for kv in sorted(unused.items())) or "none"))
    print("jump or loop targets: none (no opcode changes the cursor; ReadEnvironmentCommand.c:33)")
    print("%s: %d failing" % ("FAIL" if fails else "OK", fails))
    return 1 if fails else 0


def main(argv):
    cmds = {"opcodes": cmd_opcodes, "list": cmd_list, "dis": cmd_dis, "dump": cmd_dump, "check": cmd_check}
    if not argv or argv[0] not in cmds:
        print(__doc__)
        return 0 if not argv or argv[0] in ("-h", "--help") else 2
    return cmds[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
