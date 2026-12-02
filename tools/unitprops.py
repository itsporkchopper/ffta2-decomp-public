#!/usr/bin/env python3
"""Unit property ids: which field each getter case reads, and which script
natives read or write each id.

    unitprops.py fields [--markdown]   every property id: getter, field (offset,
                                       width, bits), src file:line of the case
    unitprops.py natives [--rom]       script natives that read or write a
                                       property id (format symbol, ids, field
                                       written); --rom adds per-client ROM
                                       program and call counts (tools/scriptvm.py)
    unitprops.py names                 every symbol whose name carries a
                                       property number, the case that uses it
                                       and whether the number equals the id
    unitprops.py check DOC             every source citation in DOC passes
                                       tools/citecheck.py, and
                                       every table row whose first two cells are
                                       an id and a getter has the field and line
                                       this tool derives; exit 1 on a mismatch

Sources are parsed on every run, so renames and line moves in src/ show up
here. The id space is one numbering split across three getters (unit record
0x00-0x29, battle slot 0x2c-0x4a, unit data 0x4d-0xb5) plus the separate
event-template numbering (1-19) of Unit_GetEventTemplateProperty.
"""
from __future__ import annotations

import os
import re
import sys
from collections import OrderedDict, defaultdict

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
SRC = os.path.join(ROOT, "src")

WIDTH = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "ptr": 4}
GETTERS = ["Unit_GetProperty", "BattleSlot_GetProperty", "UnitData_GetProperty",
           "Unit_GetEventTemplateProperty"]
DISPATCH = ["ScriptBuiltin_DispatchGameDataOperations", "ScriptBuiltin_DispatchUnitDataQueries",
            "ScriptBuiltin_GetUnitEventTemplateProperty"]


def find_src(name):
    for dp, _, fns in os.walk(SRC):
        for fn in fns:
            if fn == name + ".c":
                return os.path.join(dp, fn)
    for dp, _, fns in os.walk(SRC):
        for fn in fns:
            if fn.endswith(".c"):
                p = os.path.join(dp, fn)
                with open(p, errors="replace") as f:
                    if re.search(r"^\S.*\b%s\s*\([^;]*\)\s*\{?\s*$" % name, f.read(), re.M):
                        return p
    sys.exit("no source defines %s" % name)


def rel(p):
    return os.path.relpath(p, ROOT)


def lineno(text, pos):
    return text.count("\n", 0, pos) + 1


def num(s):
    return int(s, 0)


# --- struct layouts ---------------------------------------------------------
def parse_struct(body):
    """name -> (offset, ctype, count, bit) for a struct body (pads included)."""
    out, off, bitpos = OrderedDict(), 0, None
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    for decl in body.split(";"):
        decl = decl.strip()
        pm = re.match(r"(?:struct\s+)?\w+\s*\*\s*(\w+)$", decl)
        if pm:  # a pointer field: 4 bytes, read as a u32
            bitpos = None
            off = (off + 3) // 4 * 4
            out[pm.group(1)] = (off, "ptr", 1, None)
            off += 4
            continue
        m = re.match(r"(u8|s8|u16|s16|u32|s32)\s+(.*)$", decl, re.S)
        if not m:
            continue
        ctype, rest = m.group(1), m.group(2)
        w = WIDTH[ctype]
        for d in rest.split(","):
            d = d.strip()
            bm = re.match(r"(\w+)\s*:\s*(\d+)$", d)
            if bm:
                if bitpos is None or bitpos + int(bm.group(2)) > 8 * w:
                    bitpos, unit = 0, off
                    off += w
                out[bm.group(1)] = (unit, ctype, 1, bitpos)
                bitpos += int(bm.group(2))
                continue
            bitpos = None
            am = re.match(r"(\w+)(?:\[(\w+)\])?$", d)
            if not am:
                continue
            off = (off + w - 1) // w * w
            n = num(am.group(2)) if am.group(2) else 1
            out[am.group(1)] = (off, ctype, n, None)
            off += w * n
    return out


def struct_in(text, name):
    end = re.search(r"\}\s*%s\s*;" % name, text)
    if not end:
        sys.exit("struct %s not found" % name)
    start = text.rfind("typedef struct", 0, end.start())
    return parse_struct(text[text.index("{", start) + 1:end.start()])


def param_layout(text, func):
    """Layout of the struct func's first parameter points to: a typedef in
    text (a file-local view) or in include/*.h (a shared record type)."""
    m = re.search(r"\b%s\s*\(\s*(?:const\s+)?(\w+)\s*\*" % func, text)
    if not m:
        sys.exit("%s: no struct pointer parameter" % func)
    name = m.group(1)
    if re.search(r"\}\s*%s\s*;" % name, text):
        return struct_in(text, name)
    inc = os.path.join(ROOT, "include")
    for fn in sorted(os.listdir(inc)):
        if fn.endswith(".h"):
            h = open(os.path.join(inc, fn)).read()
            if re.search(r"\}\s*%s\s*;" % name, h):
                return struct_in(h, name)
    sys.exit("struct %s not found" % name)


# --- field descriptions ---------------------------------------------------
def field_of(expr, layout):
    """Describe what a getter's return expression reads."""
    e = expr.strip()
    if re.fullmatch(r"0", e):
        return "constant 0"
    m = re.fullmatch(r"\(u32\)\((\w+) \+ (0x[0-9a-f]+|\d+)\)", e)
    if m:
        return "%s + 0x%x" % (m.group(1), num(m.group(2)))
    m = re.fullmatch(r"\(u32\)\s*(\w+) \+ (0x[0-9a-f]+)", e)
    if m:
        return "address +0x%02x" % num(m.group(2))
    m = re.fullmatch(r"\(u32\)\s*(&?)\s*\w+->(\w+)", e)
    if m:
        o, ctype = layout[m.group(2)][:2]
        if ctype == "ptr" and not m.group(1):
            return "u32 +0x%02x" % o
        return "address +0x%02x" % o
    m = re.fullmatch(r"\*\((\w+) \*\)\(\(u8 \*\)\w+ \+ (0x[0-9a-f]+)\)", e)
    if m:
        return "%s +0x%02x" % (m.group(1), num(m.group(2)))
    m = re.fullmatch(r"\(\(Bits \*\)&\w+->(\w+)(?:\[(\d+)\])?\)->b(\d)", e)
    if m:
        o = layout[m.group(1)][0] + (int(m.group(2)) if m.group(2) else 0)
        return "bit %s of u8 +0x%02x" % (m.group(3), o)
    m = re.fullmatch(r"\w+->(\w+)(?:\[(\d+)\])?(?: & (0x[0-9a-f]+))?", e)
    if m:
        o, ctype, n, bit = layout[m.group(1)]
        ctype = "u32" if ctype == "ptr" else ctype
        if bit is not None:
            return "bit %d of %s +0x%02x" % (bit, ctype, o)
        if m.group(2):
            o += int(m.group(2)) * WIDTH[ctype]
        s = "%s +0x%02x" % (ctype, o)
        if m.group(3):
            s += " & 0x%x" % num(m.group(3))
        return s
    return "expr " + e


def cases(text, start, end, base=0):
    """(id, expr, line) for each case label in text[start:end]."""
    out = []
    seg = text[start:end]
    for m in re.finditer(r"case (0x[0-9a-f]+|\d+):\s*return ([^;]*);", seg):
        out.append((num(m.group(1)) + base, m.group(2), lineno(text, start + m.start())))
    return out


def fields():
    """[(id, getter, field, path, line, note)] in id order, getter by getter."""
    rows = []
    hdr = open(os.path.join(ROOT, "include", "unit_data.h")).read()
    # Unit_GetProperty: unit record
    p = find_src("Unit_GetProperty")
    t = open(p).read()
    lay = param_layout(t, "Unit_GetProperty")
    for i, e, ln in cases(t, 0, len(t)):
        rows.append((i, "Unit_GetProperty", field_of(e, lay), p, ln, ""))
    # BattleSlot_GetProperty: switch (id - 0x2c)
    p = find_src("BattleSlot_GetProperty")
    t = open(p).read()
    lay = param_layout(t, "BattleSlot_GetProperty")
    m = re.search(r"switch \(id - (0x[0-9a-f]+)\)", t)
    for i, e, ln in cases(t, m.end(), len(t), num(m.group(1))):
        rows.append((i, "BattleSlot_GetProperty", field_of(e, lay), p, ln, ""))
    # UnitData_GetProperty: template switch, then type switch (propertyId - 0x4d)
    p = find_src("UnitData_GetProperty")
    t = open(p).read()
    tl, yl = struct_in(hdr, "UnitTemplateData"), struct_in(hdr, "UnitTypeData")
    split = t.index("UnitType_GetData")
    tmpl = {i: (e, ln) for i, e, ln in cases(t, 0, split)}
    m = re.search(r"switch \(propertyId - (0x[0-9a-f]+)\)", t)
    for i, e, ln in cases(t, m.end(), len(t), num(m.group(1))):
        f = "type " + field_of(e, yl)
        note = ""
        if i in tmpl:
            te, tln = tmpl.pop(i)
            note = "template first: %s (line %d)" % (field_of(te, tl), tln)
        rows.append((i, "UnitData_GetProperty", f, p, ln, note))
    for i, (te, tln) in tmpl.items():
        rows.append((i, "UnitData_GetProperty", "template " + field_of(te, tl), p, tln,
                     "no type case"))
    # Unit_GetEventTemplateProperty: 0x3c-byte event template record
    p = find_src("Unit_GetEventTemplateProperty")
    t = open(p).read()
    lay = struct_in(t, "UnitEventTemplatePropertyRecordView")
    for i, e, ln in cases(t, 0, len(t)):
        rows.append((i, "Unit_GetEventTemplateProperty", field_of(e, lay), p, ln, ""))
    order = {g: k for k, g in enumerate(GETTERS)}
    rows.sort(key=lambda r: (r[1] == "Unit_GetEventTemplateProperty", r[0], order[r[1]]))
    return rows


# --- script natives -----------------------------------------------------------
def blocks(text, base=0):
    """(case value, body, line) for top-level case blocks of a switch."""
    ms = list(re.finditer(r"^    case (0x[0-9a-f]+|\d+):", text, re.M))
    for k, m in enumerate(ms):
        end = ms[k + 1].start() if k + 1 < len(ms) else len(text)
        yield num(m.group(1)) + base, text[m.start():end], lineno(text, m.start())


def field_index(rows):
    """(kind, offset, width) -> id for record and slot fields; pointers by offset."""
    idx = {}
    for i, g, f, _, _, _ in rows:
        kind = {"Unit_GetProperty": "unit", "BattleSlot_GetProperty": "slot"}.get(g)
        if not kind:
            continue
        m = re.match(r"(u8|s8|u16|s16|u32|s32) \+0x([0-9a-f]+)(?: & 0x[0-9a-f]+)?$", f)
        if m:
            idx.setdefault((kind, int(m.group(2), 16), WIDTH[m.group(1)]), i)
        m = re.match(r"address \+0x([0-9a-f]+)$", f)
        if m:
            idx.setdefault((kind, int(m.group(1), 16), "ptr"), i)
    return idx


STORE = re.compile(r"\*\((u8|s8|u16|s16|u32|s32) \*\)\(\(u8 \*\)(\(u8 \*\))?([\w.]+(?:\([^()]*\))?) \+ (0x[0-9a-f]+)\) =")
ISTORE = re.compile(r"\(\((u8|u16|s16|s32) \*\)\(\(u8 \*\)([\w.]+) \+ (0x[0-9a-f]+)\)\)\[[^\]]+\] =")
BSTORE = re.compile(r"\b(\w+)\[(0x[0-9a-f]+)\] =")


def natives(rows):
    """[(native, path, line, formats, reads, writes)] for the property dispatchers."""
    idx = field_index(rows)
    out = []
    p = find_src(DISPATCH[0])
    t = open(p).read()
    inlines = {}
    for im in re.finditer(r"static inline s32 (\w+)\(s32 o, s32 (\w)\) \{ return \(?Unit_GetProperty\(o, (\w+)\)", t):
        inlines[im.group(1)] = None if im.group(3) == im.group(2) else num(im.group(3))
    m = re.search(r"switch \(operationCode\)", t)
    for nid, body, ln in blocks(t[m.end():]):
        ln += lineno(t, m.end()) - 1
        fmts = re.findall(r"\b(g\w+ArgumentFormat)\b", body)
        reads = [("Unit_GetProperty", num(x)) for x in
                 re.findall(r"Unit_GetProperty\([\w.]+, (0x[0-9a-f]+|\d+)\)", body)]
        reads += [("Unit_GetBattleSlotProperty", num(x)) for x in
                  re.findall(r"Unit_GetBattleSlotProperty\([\w.]+, (0x[0-9a-f]+|\d+)\)", body)]
        # file-local inlines: hf(o, m) tests Unit_GetProperty(o, 8) & m, hz(o, k) is
        # Unit_GetProperty(o, k) == 0 (the static inline definitions above the switch)
        for name, const in inlines.items():
            for im in re.finditer(r"\b%s\([\w.]+, (0x[0-9a-f]+|\d+)\)" % name, body):
                reads.append(("Unit_GetProperty", const if const is not None else num(im.group(1))))
        slotvars = set(re.findall(r"(\w+) = (?:\(u8 \*\))?Unit_GetProperty\([\w.]+, 1\);", body))
        writes = []
        for sm in STORE.finditer(body):
            ctype, base, off = sm.group(1), sm.group(3), num(sm.group(4))
            if base.startswith("Unit_GetProperty(") or base in slotvars:
                kind = "slot"
            elif base == "operationScratch.unitOperand":
                kind = "unit"
            else:
                continue
            writes.append((kind, off, ctype, idx.get((kind, off, WIDTH[ctype]))))
        for sm in ISTORE.finditer(body):
            writes.append(("unit", num(sm.group(3)), sm.group(1) + "[]",
                           idx.get(("unit", num(sm.group(3)), "ptr"))))
        for sm in BSTORE.finditer(body):
            if sm.group(1) in slotvars:
                off = num(sm.group(2))
                writes.append(("slot", off, "u8", idx.get(("slot", off, 1))))
        # pointer-returning slot ids written through: p[i] = v, and i[p] = v
        for pat in (r"\(\(u8 \*\)Unit_GetBattleSlotProperty\([\w.]+, (0x[0-9a-f]+|\d+)\)\)\[[\w.]+\] =",
                    r"\(\(u8 \*\)[\w.]+\)\[Unit_GetBattleSlotProperty\([\w.]+, (0x[0-9a-f]+|\d+)\)\] ="):
            for sm in re.finditer(pat, body):
                writes.append(("slot", None, "u8[]", num(sm.group(1))))
        writes = list(OrderedDict.fromkeys(writes))
        if fmts or reads or writes:
            out.append((nid, p, ln, fmts, reads, writes))
    p = find_src(DISPATCH[1])
    t = open(p).read()
    m = re.search(r"switch \(id - (0x[0-9a-f]+)\)", t)
    for nid, body, ln in blocks(t[m.end():], num(m.group(1))):
        ln += lineno(t, m.end()) - 1
        fmts = re.findall(r"\b(g\w+ArgumentFormat)\b", body)
        reads = [("Unit_GetDataProperty", num(x)) for x in
                 re.findall(r"Unit_GetDataProperty\(\w+, (0x[0-9a-f]+|\d+)\)", body)]
        out.append((nid, p, ln, fmts, reads, []))
    p = find_src(DISPATCH[2])
    t = open(p).read()
    fm = re.findall(r"\b(g\w+ArgumentFormat)\b", t)
    out.append((0x41, p, lineno(t, t.index("ScriptVm_ReadArguments")), fm[:1],
                [("Unit_GetEventTemplateProperty", "0-9")], []))
    return out


def rom_counts():
    """(native id, defining source file) -> {client: (programs, calls)} over every
    ROM program. Keyed by file too: ids 0xb00-0xb09 are cases of both dispatchers,
    and each client's chain decides which one a call reaches."""
    sys.path.insert(0, TOOLS)
    import scriptvm as sv
    progs, calls = defaultdict(set), defaultdict(int)
    for ent, cl in sv.selected([]):
        if not cl:
            continue
        ch = sv.chain(cl)
        prog = sv.Program(ent["data"], ent["name"] or ent["slot"]).sweep()
        for ins in prog.insns:
            nid = getattr(ins, "native", None)
            if nid is None or nid not in ch.natives:
                continue
            where = ch.natives[nid].where.split(":")[0]
            if not any(os.path.basename(where) == d + ".c" for d in DISPATCH):
                continue
            key = (nid, os.path.basename(where), cl)
            progs[key].add(ent["name"] or ent["slot"])
            calls[key] += 1
    out = defaultdict(dict)
    for (nid, f, cl), ps in progs.items():
        out[(nid, f)][cl] = (len(ps), calls[(nid, f, cl)])
    return out


def fmt_reads(reads):
    return ", ".join("%s %s" % (g.replace("Unit_Get", "").replace("Property", "") or "Unit",
                                ("0x%x" % i) if isinstance(i, int) else i) for g, i in reads)


def fmt_writes(writes):
    s = []
    for kind, off, ctype, i in writes:
        where = "%s +0x%02x %s" % (kind, off, ctype) if off is not None else "%s %s" % (kind, ctype)
        s.append("%s -> id %s" % (where, ("0x%x" % i) if i is not None else "?"))
    return ", ".join(s)


def cmd_fields(args):
    md = "--markdown" in args
    if md:
        print("| id | getter | field | case |")
        print("|---|---|---|---|")
    for i, g, f, p, ln, note in fields():
        if md:
            print("| 0x%02x | %s | %s%s | %s:%d |" % (i, g, f, "; " + note if note else "", rel(p), ln))
        else:
            print("0x%02x %-30s %-34s %s:%d%s" % (i, g, f, rel(p), ln, "  " + note if note else ""))
    return 0


def cmd_natives(args):
    rows = fields()
    rc = rom_counts() if "--rom" in args else None
    for nid, p, ln, fmts, reads, writes in natives(rows):
        s = "0x%03x %s:%d %s" % (nid, rel(p), ln, " ".join(fmts) or "-")
        if reads:
            s += " reads[%s]" % fmt_reads(reads)
        if writes:
            s += " writes[%s]" % fmt_writes(writes)
        if rc is not None:
            c = rc.get((nid, os.path.basename(p)), {})
            s += " rom[%s]" % (", ".join("%s %d/%d" % (k, v[0], v[1]) for k, v in sorted(c.items()))
                               or "none")
        print(s)
    return 0


def cmd_names(args):
    rows = fields()
    nat = natives(rows)
    use = defaultdict(list)
    for nid, p, ln, fmts, reads, writes in nat:
        ids = [i for _, i in reads if isinstance(i, int)] + [w[3] for w in writes if w[3] is not None]
        for f in fmts:
            use[f].append((nid, p, ln, ids))
    syms = []
    for dp, _, fns in os.walk(os.path.join(ROOT, "config")):
        if "symbols.txt" in fns:
            for line in open(os.path.join(dp, "symbols.txt")):
                n = line.split(" ", 1)[0]
                if re.search(r"Property\d+", n):
                    syms.append(n)
    bad = 0
    for n in sorted(set(syms)):
        k = int(re.search(r"Property(\d+)", n).group(1))
        us = use.get(n, [])
        if not us:
            print("%s: not a property native's format (check by hand)" % n)
            continue
        for nid, p, ln, ids in us:
            ok = k in ids
            bad += not ok
            print("%s: native 0x%03x %s:%d ids %s %s" % (n, nid, rel(p), ln,
                  ",".join("0x%x" % i for i in ids) or "-", "ok" if ok else "MISMATCH"))
        if len(us) > 1:
            print("%s: used by %d natives" % (n, len(us)))
    print("%d symbols, %d mismatches" % (len(set(syms)), bad))
    return 1 if bad else 0


def cmd_check(args):
    if not args:
        print("usage: unitprops.py check DOC")
        return 2
    text = open(args[0]).read()
    bad = 0
    # citations: tools/citecheck.py's rules (bare names, grouped units, ranges)
    sys.path.insert(0, TOOLS)
    import citecheck
    for _, cite, reason in citecheck.check([args[0]], ROOT):
        print("%s: %s" % (cite, reason))
        bad += 1
    ncite = len(citecheck.CITE.findall(text))
    derived = {(("0x%02x" % i), g): (f + ("; " + note if note else ""), "%s:%d" % (rel(p), ln))
               for i, g, f, p, ln, note in fields()}
    nrow = 0
    for line in text.splitlines():
        cells = [c.strip() for c in line.strip().strip("|").split("|")]
        if len(cells) < 4 or not re.fullmatch(r"0x[0-9a-f]{2}", cells[0]) or cells[1] not in GETTERS:
            continue
        nrow += 1
        want = derived.get((cells[0], cells[1]))
        if want is None:
            print("no such case: %s %s" % (cells[0], cells[1]))
            bad += 1
        elif (cells[2], cells[3]) != want:
            print("row %s %s: doc has %r %r, source gives %r %r" % (cells[0], cells[1], cells[2],
                                                                    cells[3], want[0], want[1]))
            bad += 1
    print("%d citations, %d table rows checked, %d problems" % (ncite, nrow, bad))
    return 1 if bad else 0


def main(argv):
    cmds = {"fields": cmd_fields, "natives": cmd_natives, "names": cmd_names, "check": cmd_check}
    if not argv or argv[0] not in cmds:
        print(__doc__)
        return 2
    return cmds[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
