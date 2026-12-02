#!/usr/bin/env python3
"""Assembler and disassembler for the game's stack script VM (ScriptVm_*) and its program files.

One interpreter, ScriptVm_Run (src/main/ScriptVm_Run.c), runs every .sbn program:
SpCalc, the five battle calc programs, battle process programs, action
animation programs, unit AI, the "low" programs, the auction program and the
program embedded in each event file. Clients differ only in the native
callback bound with ScriptVm_BindProgram / ScriptVm_Create. The native
id -> name maps are generated from the matched C on every run (tables of
ScriptVmNativeEntry and the case labels of switch dispatchers), so renames in
src/ flow through. docs/formats/scriptvm.md documents the format.

    scriptvm.py natives [CLIENT]       the dispatch chain and every native id of a client
    scriptvm.py list                   every program file found, its name evidence and client
    scriptvm.py dis NAME|SLOT [-o F]   disassemble one program (path, or pc.idx slot like 598.2)
    scriptvm.py asm LISTING [-o F]     assemble a dis listing (- for stdin; default output is stdout)
    scriptvm.py dump [--client C]      write listings for every program to build/scripts/scriptvm/
    scriptvm.py check [--client C]     acceptance: unknown opcodes, byte coverage, branch
                                       targets, native ids and byte-for-byte reassembly
    scriptvm.py args                   bytecode argument counts against ReadArguments formats
    scriptvm.py pseudo NAME [FN]       expression-level pseudocode (one function id)

Programs are read through tools/ffta2fs.py (the file layer). Listings
contain game data and go under build/ only.
"""

import argparse
import json
import math
import os
import re
import struct
import sys
from collections import Counter, OrderedDict, defaultdict

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
SRC = os.path.join(ROOT, "src")
CONFIG = os.path.join(ROOT, "config", "usa", "arm9")
EXTRACT = os.path.join(ROOT, "extract", "usa")
OUTDIR = os.path.join(ROOT, "build", "scripts", "scriptvm")

# ---------------------------------------------------------------------------
# Instruction set (src/main/ScriptVm_Run.c; operand helpers in src/itcm/)
# name, fixed operand bytes needed (None = special), branch kind
# ---------------------------------------------------------------------------
BINOPS = {6: "add", 7: "sub", 8: "mul", 9: "div", 10: "or", 11: "and",
          12: "xor", 13: "shl", 14: "shr", 15: "pow", 16: "mod", 17: "eq",
          18: "ge", 19: "gt", 20: "le", 21: "lt", 22: "ne", 24: "land",
          25: "lor"}
OPS = {
    -1: ("nop", 2),
    0: ("push_int", 8), 1: ("push_float", 8), 2: ("push_local", 8),
    3: ("push_global", 8), 4: ("push_local_ref", 8), 5: ("push_global_ref", 8),
    23: ("not", 2), 26: ("assign", 2), 27: ("clear", 2), 28: ("sp", 4),
    29: ("enter", 2), 30: ("leave", 2), 31: ("jz", 4), 32: ("jnz", 4),
    33: ("jmp", 4), 34: ("switch", None), 35: ("loop_set", 2),
    36: ("loop", 4), 37: ("loop_push", 2), 38: ("loop_pop", 2),
    39: ("save", 2), 40: ("restore", 2), 41: ("ret_int", 2),
    42: ("ret_float", 2), 43: ("push_ret_int", 2), 44: ("push_ret_float", 2),
    45: ("return", 2), 46: ("to_int", 2), 47: ("to_float", 2),
    48: ("call", 8), 49: ("native", 4), 50: ("store_arg", 4),
    51: ("push_local_addr", 8), 52: ("push_global_addr", 8),
    53: ("push_string", None),
}
for _k, _v in BINOPS.items():
    OPS[_k] = (_v, 2)
VARTYPE = {1: "int", 2: "float", 3: "int*", 4: "float*"}
HEADER_SIZE = 0x10


def s16(d, o):
    return struct.unpack_from("<h", d, o)[0]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def s32(d, o):
    return struct.unpack_from("<i", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def f32(d, o):
    return struct.unpack_from("<f", d, o)[0]


# ---------------------------------------------------------------------------
# Program parsing
# ---------------------------------------------------------------------------
class Insn(object):
    __slots__ = ("off", "op", "length", "need", "name", "args", "targets",
                 "native", "text", "pad", "unused")

    def __init__(self, off, op, length):
        self.off, self.op, self.length = off, op, length
        self.need = length
        self.name = "?"
        self.args = ""
        self.targets = []
        self.native = None
        self.text = None
        self.pad = 0
        self.unused = 0


class Program(object):
    """Header (ScriptVm_GetContextSizeForProgram, ScriptVm_PrepareEntryCall,
    ScriptVm_CallFunction) and a linear sweep driven by the length byte
    (ScriptVm_Run.c:305-313)."""

    def __init__(self, data, name="?"):
        self.data = data
        self.name = name
        self.errors = []
        if len(data) < HEADER_SIZE:
            raise ValueError("shorter than the 16-byte header")
        (self.nfunc, self.nglobals, self.code, self.size,
         self.entry) = struct.unpack_from("<HHIII", data, 0)
        self.funcs = []
        for i in range(self.nfunc):
            fid, blk, gt, lt = struct.unpack_from("<HHHH", data, 0x10 + 8 * i)
            self.funcs.append((fid, blk << 4, gt, lt))
        self.insns = []
        self.by_off = {}
        self.cover = Counter()

    def check_header(self):
        e = []
        if self.size > len(self.data):
            e.append("size field 0x%x beyond data 0x%x" % (self.size, len(self.data)))
        if self.code < HEADER_SIZE + 8 * self.nfunc:
            e.append("code start 0x%x overlaps function table" % self.code)
        if self.code > self.size:
            e.append("code start beyond size")
        return e

    def sweep(self):
        d, end = self.data, min(self.size, len(self.data))
        self.cover["header"] = HEADER_SIZE
        self.cover["function_table"] = 8 * self.nfunc
        pad = d[HEADER_SIZE + 8 * self.nfunc:self.code]
        self.cover["table_padding"] = len(pad)
        if any(pad):
            self.errors.append("nonzero bytes between function table and code")
        pc = self.code
        while pc < end:
            op = struct.unpack_from("<b", d, pc)[0]
            if pc + 2 > end:
                self.errors.append("truncated instruction at 0x%x" % pc)
                break
            if op not in OPS:
                self.errors.append("unknown opcode %d at 0x%x" % (op, pc))
                break
            if op == 34:
                if pc + 4 > end:
                    self.errors.append("truncated switch at 0x%x" % pc)
                    break
                n = s16(d, pc + 2)
                length = (n - 1) * 8 + 12  # ScriptVm_Run.c:307-310
            else:
                length = d[pc + 1]
            ins = Insn(pc, op, length)
            if length <= 0 or pc + length > end:
                self.errors.append("bad length %d at 0x%x" % (length, pc))
                break
            fixed = OPS[op][1]
            if fixed is not None and fixed > length:
                self.errors.append("%s at 0x%x needs %d bytes, length byte says %d"
                                   % (OPS[op][0], pc, fixed, length))
                break
            self.decode(ins)
            if ins.need > length:
                self.errors.append("%s at 0x%x needs %d bytes, length byte says %d"
                                   % (ins.name, pc, ins.need, length))
                break
            tail = d[pc + ins.need:pc + length]
            ins.pad = len(tail)
            if any(tail):
                self.errors.append("nonzero padding after %s at 0x%x" % (ins.name, pc))
            self.insns.append(ins)
            self.by_off[pc] = ins
            self.cover["code"] += ins.need
            self.cover["insn_padding"] += ins.pad
            pc += length
        self.cover["trailing"] = max(0, len(d) - pc) if pc >= end else 0
        if pc != end:
            self.cover["unswept"] = end - pc
        return self

    def decode(self, ins):
        d, o, op = self.data, ins.off, ins.op
        name, need = OPS[op]
        ins.name = name
        if need is not None:
            ins.need = need
        if op in (0, 1, 2, 3, 4, 5):
            ins.unused = u16(d, o + 2)
            if op == 0:
                ins.args = "%d" % s32(d, o + 4)
            elif op == 1:
                ins.args = "%r" % round(f32(d, o + 4), 6)
            else:
                idx, mode = s16(d, o + 4), s16(d, o + 6)
                scope = "local" if op in (2, 4) else "global"
                ins.args = "%s[%d]:%s" % (scope, idx, VARTYPE.get(mode, "mode%d" % mode))
        elif op in (51, 52):
            ins.unused = u16(d, o + 2)
            idx, mode = s16(d, o + 4), s16(d, o + 6)
            scope = "local" if op == 51 else "global"
            ins.args = "&%s[%d]:%s" % (scope, idx, VARTYPE.get(mode, "mode%d" % mode))
        elif op in (28, 50):
            ins.args = "%+d" % s16(d, o + 2)
        elif op in (31, 32, 33, 36):
            ins.targets = [o + s16(d, o + 2)]
        elif op == 48:
            ins.unused = u16(d, o + 2)
            ins.targets = [o + s32(d, o + 4)]
        elif op == 49:
            ins.native = u16(d, o + 2)
        elif op == 34:
            n = s16(d, o + 2)
            ins.need = 4 + 8 * max(n, 0)
            cases = []
            for j in range(max(n, 0)):
                v = s32(d, o + 4 + 8 * j)
                t = o + s32(d, o + 8 + 8 * j)
                cases.append((v, t))
                ins.targets.append(t)
            ins.args = cases
        elif op == 53:
            raw = d[o + 2:o + ins.length]
            z = raw.find(b"\0")
            if z < 0:
                ins.need = ins.length + 1  # forces an error: no terminator
            else:
                ins.need = 2 + z + 1
                ins.text = raw[:z]

    # --- control flow -------------------------------------------------------
    def roots(self):
        """Entry offset (ScriptVm_PrepareEntryCall.c:5; 0 in programs only
        entered through the function table, which point at code), every
        function-table entry and every call target."""
        r = OrderedDict()
        if self.entry >= self.code:
            r[self.entry] = "entry"
        for fid, off, _, _ in self.funcs:
            r.setdefault(off, "fn_%d" % fid)
        for ins in self.insns:
            if ins.op == 48:
                for t in ins.targets:
                    r.setdefault(t, "sub_%04x" % t)
        return r

    def successors(self, ins):
        nxt = ins.off + ins.length
        if ins.op in (33,):
            return list(ins.targets)
        if ins.op == 45:
            return []
        if ins.op == 48:
            return [nxt] + list(ins.targets)
        return [nxt] + list(ins.targets)

    def reachable(self):
        seen = set()
        work = [o for o in self.roots() if o in self.by_off]
        while work:
            o = work.pop()
            if o in seen or o not in self.by_off:
                continue
            seen.add(o)
            for s in self.successors(self.by_off[o]):
                if s in self.by_off and s not in seen:
                    work.append(s)
        return seen

    def dead_functions(self):
        """Unreachable 'enter' instructions on a 16-byte boundary: function
        bodies nothing in the program calls (the table and op 48 are the
        only ways in)."""
        reach = self.reachable()
        return [i.off for i in self.insns if i.op == 29 and i.off % 16 == 0 and i.off not in reach]

    def check_targets(self):
        bad = []
        for o in self.roots():
            if o not in self.by_off:
                bad.append("root 0x%x not on an instruction boundary" % o)
        for ins in self.insns:
            for t in ins.targets:
                if t not in self.by_off:
                    bad.append("%s at 0x%x targets 0x%x, not an instruction"
                               % (ins.name, ins.off, t))
        return bad

    def check_tree(self):
        """ScriptVm_CallFunction.c:12-36 walks the table as a binary tree
        from index 0: greater ids at +4, lesser at +6, 0xffff = none."""
        bad = []
        if not self.funcs:
            return bad
        seen = set()

        def walk(i, lo, hi):
            if i == 0xFFFF:
                return
            if i >= len(self.funcs) or i in seen:
                bad.append("function tree index %d invalid or revisited" % i)
                return
            seen.add(i)
            fid, _, gt, lt = self.funcs[i]
            if not (lo < fid < hi):
                bad.append("function id %d breaks tree order" % fid)
            walk(gt, fid, hi)
            walk(lt, lo, fid)
        walk(0, -1, 0x10000)
        if len(seen) != len(self.funcs):
            bad.append("%d of %d functions unreachable through the tree"
                       % (len(self.funcs) - len(seen), len(self.funcs)))
        return bad

    def native_argc(self):
        """Argument count of each native call from the bytecode: callers
        reserve N slots (sp +N), store each argument (store_arg), call, then
        release them (sp -N) right after the call."""
        out = {}
        for i, ins in enumerate(self.insns):
            if ins.op not in (49, 48):
                continue
            n = 0
            if i + 1 < len(self.insns) and self.insns[i + 1].op == 28:
                v = s16(self.data, self.insns[i + 1].off + 2)
                if v < 0:
                    n = -v
            out[ins.off] = n
        return out


# ---------------------------------------------------------------------------
# ROM data by symbol (format strings)
# ---------------------------------------------------------------------------
_SYMS = None
_IMAGES = None


def symbols():
    global _SYMS
    if _SYMS is None:
        _SYMS = {}
        files = [("main", os.path.join(CONFIG, "symbols.txt"))]
        ovd = os.path.join(CONFIG, "overlays")
        if os.path.isdir(ovd):
            for ov in sorted(os.listdir(ovd)):
                files.append((ov, os.path.join(ovd, ov, "symbols.txt")))
        for mod, path in files:
            if not os.path.exists(path):
                continue
            for line in open(path):
                m = re.match(r"(\S+) kind:(\w+)\S* addr:0x([0-9a-fA-F]+)", line)
                if m:
                    _SYMS.setdefault(m.group(1), (mod, int(m.group(3), 16)))
    return _SYMS


def images():
    global _IMAGES
    if _IMAGES is None:
        _IMAGES = {"main": (0x02000000, open(os.path.join(EXTRACT, "arm9", "arm9.bin"), "rb").read())}
        y = os.path.join(EXTRACT, "arm9_overlays", "overlays.yaml")
        if os.path.exists(y):
            cur = {}
            for line in open(y):
                m = re.match(r"\s*-?\s*(id|base_address|file_name):\s*(\S+)", line)
                if m:
                    cur[m.group(1)] = m.group(2)
                    if m.group(1) == "file_name":
                        p = os.path.join(EXTRACT, "arm9_overlays", cur["file_name"])
                        if os.path.exists(p):
                            _IMAGES["ov%03d" % int(cur["id"])] = (int(cur["base_address"]), open(p, "rb").read())
                        cur = {}
    return _IMAGES


def read_cstr(sym):
    s = symbols().get(sym)
    if s is None:
        return None
    mod, addr = s
    img = images().get(mod)
    if img is None:
        return None
    base, data = img
    o = addr - base
    if not (0 <= o < len(data)):
        return None
    e = data.find(b"\0", o)
    return data[o:e].decode("latin-1")


def format_argc(fmt):
    """ScriptVm_ReadArguments (src/itcm/ScriptVm_ReadArguments.c) consumes
    one stack slot per %d or %f."""
    return len(re.findall(r"%[df]", fmt))


# ---------------------------------------------------------------------------
# C source index: function bodies and native tables
# ---------------------------------------------------------------------------
_CINDEX = None
CALL_RE = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "case", "do",
            "else", "goto", "default"}


def strip_comments(t):
    return re.sub(r"//[^\n]*|/\*.*?\*/", lambda m: " " * len(m.group()), t, flags=re.S)


class CFunc(object):
    def __init__(self, name, path, line, params, body, body_line):
        self.name, self.path, self.line = name, path, line
        self.params, self.body, self.body_line = params, body, body_line

    def where(self, pos=None):
        rel = os.path.relpath(self.path, ROOT)
        if pos is None:
            return "%s:%d" % (rel, self.line)
        return "%s:%d" % (rel, self.body_line + self.body[:pos].count("\n"))


def match_brace(t, i):
    depth = 0
    n = len(t)
    while i < n:
        c = t[i]
        if c in "\"'":
            q = c
            i += 1
            while i < n and t[i] != q:
                i += 2 if t[i] == "\\" else 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


DEF_RE = re.compile(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)[ \t]*\(([^;{}]*?)\)\s*\{", re.M)
TABLE_RE = re.compile(r"ScriptVmNativeEntry\s+(\w+)\s*\[\s*\]\s*=\s*\{(.*?)\};", re.S)
ENTRY_RE = re.compile(r"\{\s*(0x[0-9a-fA-F]+|\d+)\s*,\s*(\w+)\s*\}")


def index_source(text, path, funcs, tables):
    """Add the function definitions and ScriptVmNativeEntry tables of one
    C file to the index."""
    text = strip_comments(text)
    for m in TABLE_RE.finditer(text):
        line = text[:m.start()].count("\n") + 1
        ents = [(int(a, 0), b) for a, b in ENTRY_RE.findall(m.group(2))]
        tables[m.group(1)] = (os.path.relpath(path, ROOT), line, ents)
    for m in DEF_RE.finditer(text):
        name = m.group(1)
        if name in KEYWORDS:
            continue
        ob = m.end() - 1
        cb = match_brace(text, ob)
        if cb < 0:
            continue
        pnames = []
        for p in m.group(2).split(","):
            mm = re.search(r"(\w+)\s*(\[[^\]]*\])?$", p.strip())
            pnames.append(mm.group(1) if mm else p.strip())
        line = text[:m.start()].count("\n") + 1
        body_line = text[:ob].count("\n") + 1
        funcs.setdefault(name, CFunc(name, path, line, pnames, text[ob:cb + 1], body_line))


def cindex():
    global _CINDEX
    if _CINDEX is not None:
        return _CINDEX
    funcs, tables = {}, {}
    for dirpath, _, names in os.walk(SRC):
        for fn in sorted(names):
            if fn.endswith(".c"):
                path = os.path.join(dirpath, fn)
                try:
                    index_source(open(path, encoding="latin-1").read(), path, funcs, tables)
                except OSError:
                    continue
    _CINDEX = (funcs, tables)
    return _CINDEX


def reset_caches():
    global _CINDEX
    _CINDEX = None
    _ISD.clear()
    _CHAINS.clear()


def calls_in(text):
    out = []
    for m in CALL_RE.finditer(text):
        n = m.group(1)
        if n in KEYWORDS:
            continue
        out.append((n, m.start()))
    return out


# ---------------------------------------------------------------------------
# Dispatch chains
# ---------------------------------------------------------------------------
NONNATIVE_CALLS = {"ScriptVm_ReadArguments", "ScriptVm_DispatchNativeFunction"}


class Native(object):
    def __init__(self, nid, name, where, layer, argc, fmts, kind):
        self.id, self.name, self.where, self.layer = nid, name, where, layer
        self.argc, self.fmts, self.kind = argc, fmts, kind


def read_argument_formats(text):
    """Format symbols passed to ScriptVm_ReadArguments in a body, with the
    number of %d/%f in each (read from the ROM)."""
    out = []
    for m in re.finditer(r"ScriptVm_ReadArguments\s*\(\s*[^,]+,\s*(\w+)", text):
        sym = m.group(1)
        fmt = read_cstr(sym)
        out.append((sym, fmt, format_argc(fmt) if fmt is not None else None))
    return out


def argc_of(fmts, text="", vm=None):
    """One count when every ReadArguments format agrees; None (unknown) when
    they disagree, or when there is none but the body hands the VM to
    another function, which may read the arguments itself."""
    counts = set(f[2] for f in fmts if f[2] is not None)
    if len(counts) == 1:
        return counts.pop()
    if fmts:
        return None
    if vm:
        for n, _, argtext in calls_with_args(text):
            if n not in NONNATIVE_CALLS and re.search(r"\b%s\b" % re.escape(vm), argtext):
                return None
    return 0


def analyze_dispatcher(name):
    """Layers of a native callback in evaluation order, derived from the C
    text: ('table', sym, count, where), ('switch', offset, cases, where)
    with cases (id, body, where, prehook), then ('fallback', callee, where)
    or ('terminal', where). A case whose body reaches the fallback without
    returning is a pre-hook: the fallback still resolves that id."""
    funcs, tables = cindex()
    f = funcs.get(name)
    if f is None:
        return [("missing", name)]
    body = f.body
    idp = f.params[1] if len(f.params) > 1 else "@none"
    labels = goto_labels(body)
    events = []
    for m in re.finditer(r"ScriptVm_DispatchNativeFunction\s*\(", body):
        close = match_paren(body, m.end() - 1)
        args = [a.strip() for a in split_args(body[m.end():close])]
        if len(args) >= 4:
            events.append((m.start(), ("table", args[2], int(args[3], 0), f.where(m.start()))))
    mask = list(body)
    default = None
    for m in re.finditer(r"\bswitch\s*\(", body):
        close = match_paren(body, m.end() - 1)
        expr = body[m.end():close].strip()
        off, ok = 0, False
        mm = re.match(r"\(?\s*(\w+)\s*-\s*(0x[0-9a-fA-F]+|\d+)\s*\)?$", expr)
        if mm and mm.group(1) == idp:
            off, ok = int(mm.group(2), 0), True
        elif expr == idp:
            ok = True
        elif re.match(r"\w+$", expr):
            am = re.search(r"\b%s\s*=\s*%s\s*-\s*(0x[0-9a-fA-F]+|\d+)\s*;" % (re.escape(expr), re.escape(idp)), body)
            if am:
                off, ok = int(am.group(1), 0), True
        if not ok:
            continue
        ob = body.find("{", close)
        cb = match_brace(body, ob)
        cases, default = parse_cases(body[ob:cb + 1], ob, f, off)
        cases = [(nid, resolve_goto(text, labels), where) for nid, text, where in cases]
        events.append((m.start(), ("switch", off, cases, f.where(m.start()))))
        for i in range(m.start(), cb + 1):
            mask[i] = " "
        break
    ifcases = []
    for m in re.finditer(r"\bif\s*\(\s*%s\s*==\s*(0x[0-9a-fA-F]+|\d+)\s*\)\s*\{" % re.escape(idp), body):
        ob = m.end() - 1
        cb = match_brace(body, ob)
        if not ifcases:
            events.append((m.start(), ("switch", 0, ifcases, f.where(m.start()))))
        ifcases.append((int(m.group(1), 0), body[ob:cb + 1], f.where(m.start())))
        for i in range(m.start(), cb + 1):
            mask[i] = " "
    outside = "".join(mask)
    events.sort(key=lambda e: e[0])
    layers = []
    for _, l in events:
        if l[0] == "switch":
            l = ("switch", l[1], [(nid, text, where, prehook(text)) for nid, text, where in l[2]], l[3])
        layers.append(l)
    # fallback: a dispatcher called from the default case or outside the
    # switch, preferring a call that passes the id parameter on
    cands = []
    if default is not None:
        cands.append((resolve_goto(default[0], labels), default[1]))
    jumped = set(re.findall(r"goto\s+(\w+)", outside))
    if default is not None:
        jumped |= set(re.findall(r"goto\s+(\w+)", default[0]))
    for lname in sorted(jumped):
        if lname in labels:
            cands.append(labels[lname])
    cands.append((outside, 0))
    fb = None
    for want_id in (True, False):
        for text, base in cands:
            for n, p, argtext in calls_with_args(text):
                if n in NONNATIVE_CALLS or n == name or n not in funcs:
                    continue
                if want_id and not re.search(r"\b%s\b" % re.escape(idp), argtext):
                    continue
                if not is_dispatcher(n):
                    continue
                fb = (n, f.where(base + p))
                break
            if fb:
                break
        if fb:
            break
    if fb:
        for k, l in enumerate(layers):
            if l[0] == "switch":
                keep = []
                for c in l[2]:
                    calls = [n for n, _, _ in calls_with_args(c[1]) if n not in NONNATIVE_CALLS]
                    if calls == [fb[0]] and re.match(r"\s*\{?\s*return\b", c[1]):
                        continue  # the case only forwards to the fallback
                    keep.append(c)
                layers[k] = (l[0], l[1], keep, l[3])
    layers.append(("fallback", fb[0], fb[1]) if fb else ("terminal", f.where()))
    return layers


def match_paren(t, i):
    depth = 0
    while i < len(t):
        if t[i] == "(":
            depth += 1
        elif t[i] == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def split_args(t):
    out, depth, cur = [], 0, ""
    for c in t:
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    out.append(cur)
    return out


def goto_labels(body):
    """label -> (text up to the next label, position in the body)."""
    out = {}
    ms = [m for m in re.finditer(r"(?m)^\s*([A-Za-z_]\w*)\s*:(?!:)", body)
          if m.group(1) not in ("default", "case")]
    for k, m in enumerate(ms):
        end = ms[k + 1].start() if k + 1 < len(ms) else len(body)
        out[m.group(1)] = (body[m.end():end], m.end())
    return out


def resolve_goto(text, labels):
    m = re.match(r"\s*\{?\s*goto\s+(\w+)\s*;\s*\}?\s*$", text)
    if m and m.group(1) in labels:
        return labels[m.group(1)][0]
    return text


def prehook(text):
    """The body does its work and then jumps on to the fallback."""
    return "return" not in text and re.search(r"goto\s+\w+\s*;\s*\}?\s*$", text) is not None


def calls_with_args(text):
    for m in CALL_RE.finditer(text):
        n = m.group(1)
        if n in KEYWORDS:
            continue
        close = match_paren(text, m.end() - 1)
        yield n, m.start(), text[m.end():close] if close > 0 else ""


_ISD = {}


def is_dispatcher(n):
    if n in _ISD:
        return _ISD[n]
    funcs, _ = cindex()
    g = funcs.get(n)
    r = False
    if g is not None and len(g.params) >= 2:
        if "ScriptVm_DispatchNativeFunction" in g.body:
            r = True
        else:
            idp = g.params[1]
            if re.search(r"\bswitch\s*\(\s*\(?\s*%s\b" % re.escape(idp), g.body) or \
               re.search(r"\b\w+\s*=\s*%s\s*-\s*(0x[0-9a-fA-F]+|\d+)\s*;" % re.escape(idp), g.body):
                r = True
    _ISD[n] = r
    return r


def parse_cases(sbody, base, f, off):
    """Top-level case labels of a switch body (text from its '{')."""
    labels = []
    depth = 0
    i = 0
    n = len(sbody)
    while i < n:
        c = sbody[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        elif depth == 1:
            m = re.match(r"(case\s+(-?0x[0-9a-fA-F]+|-?\d+)\s*:|default\s*:)", sbody[i:])
            if m and (i == 0 or not (sbody[i - 1].isalnum() or sbody[i - 1] == "_")):
                v = None if m.group(1).startswith("default") else int(m.group(2), 0)
                labels.append((i, i + m.end(), v))
                i += m.end()
                continue
        i += 1
    cases = []
    default = None
    groups = []
    for k, (s, e, v) in enumerate(labels):
        nxt = labels[k + 1][0] if k + 1 < len(labels) else n - 1
        groups.append((v, s, e, nxt))
    # consecutive labels with empty bodies share the next body
    pending = []
    for v, s, e, nxt in groups:
        text = sbody[e:nxt]
        pending.append((v, s))
        if text.strip() == "":
            continue
        for pv, ps in pending:
            if pv is None:
                default = (text, base + e)
            else:
                cases.append((pv + off, text, f.where(base + ps)))
        pending = []
    for pv, ps in pending:
        if pv is not None:
            cases.append((pv + off, "", f.where(base + ps)))
    return cases, default


RESULT_FIELDS = r"(?:scriptResult|f208|result|nativeResult|intResult)"


def case_name(text, dispatcher):
    """Name a switch case. A short case that stores one expression into the
    VM result word is named by that expression, with the ReadArguments
    outputs renamed a0, a1, ...: (Unit_GetProperty(a0,8)&0x1)!=0. Otherwise
    by the calls it makes, keeping literal arguments: Unit_GetProperty(_,9)."""
    argmap = {}
    for m in re.finditer(r"ScriptVm_ReadArguments\s*\(", text):
        close = match_paren(text, m.end() - 1)
        outs = [a.strip() for a in split_args(text[m.end():close])][2:]
        for a in outs:
            v = a.lstrip("&").strip()
            argmap.setdefault(v, "a%d" % len(argmap))
    stmts = [x.strip() for x in re.split(r";", re.sub(r"[{}]", " ", text)) if x.strip()]
    stmts = [x for x in stmts if not x.startswith("ScriptVm_ReadArguments") and not re.match(r"return\b", x)
             and not re.match(r"(s32|u32|s16|u16|u8|s8|void|const|struct)\b", x)
             and not re.match(r"if\s*\(\s*\w+->f2d8", x)]
    if len(stmts) == 1:
        m = re.match(r"\w+->%s\s*=\s*(.+)$" % RESULT_FIELDS, stmts[0], re.S)
        if not m and re.search(r"[^=!<>]=[^=]", stmts[0]) and not re.search(r"\b\w+\s*\(", stmts[0].split("=")[0]):
            m = re.match(r"(.+)$", stmts[0], re.S)
        if m:
            e = re.sub(r"\s+", "", m.group(1))
            e = e.replace("operationScratch.", "")
            for v in sorted(argmap, key=len, reverse=True):
                e = re.sub(r"(?<![\w.])%s(?!\w)" % re.escape(v.replace("operationScratch.", "")), argmap[v], e)
            if len(e) <= 72:
                return e
    fm = re.findall(r"ScriptVm_ReadArguments\s*\(\s*[^,]+,\s*(\w+)", text)
    if len(set(fm)) == 1:
        # the ReadArguments format symbol is named after the operation
        nm = re.sub(r"^g(ScriptBuiltin|BattleScript|BattleCalc|EventScript|Battle)?", "", fm[0])
        nm = re.sub(r"(ArgumentFormat|ArgFormat|Format)(Storage)?$", "", nm)
        if nm:
            return nm
    names = []
    for n, _, argtext in calls_with_args(text):
        if n in NONNATIVE_CALLS:
            continue
        parts = [a.strip() for a in split_args(argtext)]
        lit = [a if re.match(r"^-?(0x[0-9a-fA-F]+|\d+)$", a) else "_" for a in parts if a != ""]
        nm = "%s(%s)" % (n, ",".join(lit)) if any(x != "_" for x in lit) else n
        if nm not in names:
            names.append(nm)
    if not names:
        return "%s:inline" % dispatcher
    return "+".join(names[:3]) + ("+..." if len(names) > 3 else "")


class Chain(object):
    """Every native id a callback resolves, first match wins, as
    ScriptVm_DispatchNativeFunction and the switch dispatchers evaluate."""

    def __init__(self, callback):
        self.callback = callback
        self.layers = []
        self.natives = {}
        self.terminal = None
        self.prehooks = {}
        funcs, tables = cindex()
        seen = set()
        cur = callback
        while cur and cur not in seen:
            seen.add(cur)
            layers = analyze_dispatcher(cur)
            nxt = None
            for l in layers:
                self.layers.append((cur,) + l)
                if l[0] == "table":
                    sym, cnt, where = l[1], l[2], l[3]
                    t = tables.get(sym)
                    if t is None:
                        continue
                    path, line, ents = t
                    for nid, fn in ents[:cnt]:
                        if nid in self.natives:
                            continue
                        g = funcs.get(fn)
                        fm = read_argument_formats(g.body) if g else []
                        argc = argc_of(fm, g.body, g.params[0] if g and g.params else None) if g else None
                        self.natives[nid] = Native(nid, fn, g.where() if g else "%s:%d" % (path, line),
                                                   "%s[%s]" % (cur, sym), argc, fm, "table")
                elif l[0] == "switch":
                    for nid, text, where, pre in l[2]:
                        if nid in self.natives:
                            continue
                        if pre:
                            self.prehooks.setdefault(nid, (case_name(text, cur), where))
                            continue
                        fm = read_argument_formats(text)
                        vmp = funcs[cur].params[0] if funcs.get(cur) and funcs[cur].params else None
                        self.natives[nid] = Native(nid, case_name(text, cur), where, cur + " case",
                                                   argc_of(fm, text, vmp), fm, "case")
                elif l[0] == "fallback":
                    nxt = l[1]
                elif l[0] == "terminal":
                    self.terminal = (cur, l[1])
            cur = nxt
        # a pre-hook id that no later layer resolves is still handled
        for nid, (nm, where) in self.prehooks.items():
            if nid not in self.natives:
                self.natives[nid] = Native(nid, nm, where, "pre-hook only", 0, [], "prehook")

    def table_counts(self):
        """Count literal passed to ScriptVm_DispatchNativeFunction against the
        array length."""
        _, tables = cindex()
        out = []
        for l in self.layers:
            if l[1] == "table":
                t = tables.get(l[2])
                out.append((l[2], l[3], len(t[2]) if t else None, l[4]))
        return out


# ---------------------------------------------------------------------------
# Clients: which callback runs which program (C evidence in the comments)
# ---------------------------------------------------------------------------
CLIENTS = OrderedDict([
    # BattleCalc_LoadSpCalcScriptVm.c:10-11
    ("spcalc", ("ScriptBuiltin_DispatchGameDataOperations", [r"battle/calc/sp_calc\.sbn$"])),
    # BattleCalc_LoadResourcesTask.c:15 (gBattleCalcProgramPaths), BattleCalc_CallFunction.c:11
    ("battlecalc", ("BattleCalc_DispatchNative", [r"battle/calc/(e|h|t|t_mix|v)_calc\.sbn$"])),
    # BattleContextRuntime.c:171 -> BattleContextRuntime.c:89; replacements
    # (ScriptBuiltin_RequestProgramFileReplacement returns 3) BattleContextRuntime.c:294-306
    ("battleprocess", ("BattleScript_DispatchBuiltinOrNative",
                       [r"battle/(atprocess|btlprocess|dspproc|charshow)\.sbn$", r"^debug/.*\.sbn$"])),
    # BattleScript_LoadProgramAndCreateVm.c:26-37; BattleVisual_PrepareAndPlayActionAnimations.c:115,122,210;
    # BattleVisual_RunUnitPairScriptSequence.c:73-80; the action visual layer
    # BattleVisual_RunActionAnimationEffects.c:206 falls back to BattleScript_DispatchNative
    ("action", ("BattleScript_DispatchActionVisualNative",
                [r"battle/abtanim/(abt\d{4}|spa\d{4}|mburst)\.sbn$"])),
    ("pairscript", ("BattleScript_DispatchNative", [r"battle/abtanim/cride(off)?\.sbn$"])),
    # BattleUnitAiRuntime.c (gBattleUnitAiProgramPathFormatStorage),
    # BattleUnitAiRuntime.c:496
    ("ai", ("Battle_DispatchAiVmNative", [r"battle/ai/ai\d{4}\.sbn$"])),
    # BattleScript_LoadLowScriptBlocking.c:16, BattleScript_LoadRuntimeTask.c:11-13,
    # BattleScript_CreateVmContextWithAllocator.c:10
    ("low", ("BattleScript_DispatchRuntimeGameDataOperations", [r"battle/low/low[0-9a-f]{3}\.sbn$"])),
    # AuctionBidderRuntime.c (gAuctionResourceFileNames[2]), AuctionBidderRuntime.c:638, :758
    ("auction", ("Auction_HandleScriptCommand", [r"^auction/AuctionMain\.sbn$"])),
    # EventScriptArchiveResources.c:127-134
    ("event", ("EventScript_DispatchVmNative", [r"^event:"])),
])
# A second callback is stored into the VM while it runs:
# BattleUnitAiRuntime.c:494 rebinds the low runtime VM to
# Battle_DispatchUnitAiGameDataNative during AI planning.
ALT_CALLBACKS = {"low": ["Battle_DispatchUnitAiGameDataNative"]}


def client_of(name):
    for c, (_, pats) in CLIENTS.items():
        for p in pats:
            if re.search(p, name):
                return c
    return None


# ---------------------------------------------------------------------------
# Files
# ---------------------------------------------------------------------------
def load_ffta2fs():
    """tools/ffta2fs.py, the file layer."""
    if TOOLS not in sys.path:
        sys.path.insert(0, TOOLS)
    import ffta2fs  # noqa
    return ffta2fs


class Files(object):
    """The seam to the file layer: pc.bin entries, path lookup, paks."""

    def __init__(self, rom=None):
        self.mod = load_ffta2fs()
        self.fs = self.mod.open_rom(rom or os.environ.get("FFTA2_ROM") or os.path.join(ROOT, "baserom.nds"))

    def entries(self):
        for r in self.fs.pc.entries():
            yield r.id, r.offset, r.size, r

    def data(self, ref):
        return self.fs.pc.entry_bytes(ref)

    def lookup(self, path):
        return self.fs.pc.resolve(path)

    def pak(self, idx, pak):
        return self.fs.pak(idx, pak)


_FILES = None


def files():
    global _FILES
    if _FILES is None:
        _FILES = Files()
    return _FILES


def looks_like_program(d):
    if len(d) < HEADER_SIZE:
        return False
    nf, ng, cs, sz, ent = struct.unpack_from("<HHIII", d, 0)
    return (sz == len(d) and cs == ((HEADER_SIZE + 8 * nf + 15) & ~15)
            and ent < sz and cs <= sz)


# Format families: the id ranges come from the loaders.
FAMILIES = [
    # BattleUnitAiRuntime.c:234-236 prints Battle_ResolveUnitAiProgramIndex,
    # the u16 battle slot property 0x39 (BattleSlot_GetProperty.c:27), with %4.4d
    ("battle/ai/ai%04d.sbn", range(10000)),
    # BattleScript_LoadRuntimeTask.c:11 prints (s16)o->f4, which
    # BattleScript_StartRuntimeLoad.c sets from its second argument; both
    # callers pass 0 (BattleCalc_AcquireRuntime.c:22,
    # ScriptBuiltin_RunUnitBattleScript.c), so only low000 is ever loaded
    ("battle/low/low%03x.sbn", range(1)),
    # BattleScript_LoadProgramAndCreateVm.c:26 and
    # BattleVisual_PrepareAndPlayActionAnimations.c:121 print %4.4d
    ("battle/abtanim/abt%04d.sbn", range(10000)),
    ("battle/abtanim/spa%04d.sbn", range(10000)),
]


# Paths a loader builds from a constant: BattleScript_StartRuntimeLoad is
# only ever called with id 0 (BattleCalc_AcquireRuntime.c:22,
# ScriptBuiltin_RunUnitBattleScript.c), printed with gBattleLowScriptPathFmt
# by BattleScript_LoadLowScriptBlocking.c:16.
LOADER_PATHS = ["battle/low/low000.sbn"]


def rom_sbn_paths():
    paths = set()
    imgs = images()
    for mod, (base, data) in imgs.items():
        for m in re.finditer(rb"[A-Za-z_][\x21-\x7e]{2,}\.sbn\x00", data):
            paths.add(m.group()[:-1].decode("latin-1"))
    for sym in ("gAuctionResourceFileNames",):
        pass
    return paths


def auction_paths():
    """AuctionBidderRuntime.c: resource 2 (AuctionBidderRuntime.c:638)
    is gAuctionSharedResourcePathFmt % gAuctionResourceFileNames[2]; the
    pointer is read inside the table's own overlay."""
    s = symbols().get("gAuctionResourceFileNames")
    fmt = read_cstr("gAuctionSharedResourcePathFmt")
    if s is None or fmt is None:
        return []
    mod, addr = s
    base, data = images()[mod]
    p = u32(data, addr - base + 4 * 2)
    if not (base <= p < base + len(data)):
        return []
    e = data.find(b"\0", p - base)
    return [fmt % data[p - base:e].decode("latin-1")]


def programs():
    """Every ScriptVm program file in pc.bin: (key, name, evidence, data)."""
    ar = files()
    found = OrderedDict()
    for rid, off, size, ref in ar.entries():
        d = ar.data(ref)
        if looks_like_program(d):
            found[off] = {"slot": rid, "off": off, "size": size,
                          "names": [], "data": d}
    # exact paths: ROM strings, auction resource name, op 53 strings (fixpoint)
    todo = sorted(rom_sbn_paths() | set(auction_paths()) | set(LOADER_PATHS))
    done = set()
    while todo:
        p = todo.pop()
        if p in done:
            continue
        done.add(p)
        r = ar.lookup(p)
        if r is not None and r.offset in found:
            found[r.offset]["names"].append((p, "exact"))
            prog = Program(found[r.offset]["data"]).sweep()
            for ins in prog.insns:
                if ins.text and ins.text.endswith(b".sbn"):
                    todo.append(ins.text.decode("latin-1"))
    # families: smallest id whose path resolves to an unnamed entry
    for fmt, rng in FAMILIES:
        for i in rng:
            p = fmt % i
            r = ar.lookup(p)
            if r is None or r.offset not in found:
                continue
            ent = found[r.offset]
            if any(ev == "exact" for _, ev in ent["names"]):
                continue
            ent["names"].append((p, "family"))
    out = []
    for off, ent in found.items():
        exact = [n for n, ev in ent["names"] if ev == "exact"]
        fam = [n for n, ev in ent["names"] if ev == "family"]
        ent["candidates"] = fam
        if exact:
            ent["name"], ent["evidence"] = exact[0], "exact"
        elif fam:
            ent["name"], ent["evidence"] = pick_family(fam, ent["data"])
        else:
            ent["name"], ent["evidence"] = None, "none"
        out.append(ent)
    out.extend(event_programs())
    return out


# EventScriptArchiveResources.c:172-183 reads a nonzero programEntryIndex
# from btscr_all.pak through battleProgramArchive (line 50). Lines 128-136
# bind the program to the event's ScriptVm context.
BTSCR = ("event/rom/btscr_all_rom.idx", "event/rom/btscr_all.pak")


def event_programs():
    out = []
    pak = files().pak(*BTSCR)
    for i in range(pak.count()):
        try:
            d = pak.read(i)
        except Exception:  # type 7 records: no file (ffta2fs FormatError)
            continue
        if d and looks_like_program(d):
            out.append({"slot": "btscr:%d" % i, "off": i, "size": len(d), "data": d,
                        "names": [], "candidates": [],
                        "name": "event:btscr_all.pak/%03d" % i, "evidence": "pak"})
    return out


def family_id(n):
    m = re.search(r"([0-9a-f]{3,4})\.sbn$", n)
    return int(m.group(1), 16 if "/low/" in n else 10)


def pick_family(names, data):
    """A family path only says which bucket a printf name lands in; several
    families land in every bucket. Keep the families whose client chain
    resolves every native id the program calls; within the family take the
    smallest id. Evidence "family+natives" when exactly one family is left,
    "family?" when several are."""
    prog = Program(data).sweep()
    ids = set(i.native for i in prog.insns if i.op == 49)
    byfam = defaultdict(list)
    for n in names:
        byfam[client_of(n)].append(n)
    ok = [c for c in byfam if c and ids <= set(chain(c).natives)]
    if len(ok) == 1:
        return sorted(byfam[ok[0]], key=family_id)[0], "family+natives"
    if not ok:
        return None, "none"
    pool = [n for c in ok for n in byfam[c]]
    return sorted(pool, key=lambda n: (family_id(n), n))[0], "family?"


BINSYM = {"add": "+", "sub": "-", "mul": "*", "div": "/", "or": "|", "and": "&",
          "xor": "^", "shl": "<<", "shr": ">>", "pow": "**", "mod": "%", "eq": "==",
          "ge": ">=", "gt": ">", "le": "<=", "lt": "<", "ne": "!=", "land": "&&",
          "lor": "||"}


def var_name(scope, idx):
    """local[-1] is the return slot ScriptVm_PushArgumentsV / op 48 push;
    the caller's arguments sit below it (local[-2] = arg0); op 28 after
    'enter' reserves the locals local[0..]."""
    if scope == "local":
        return "arg%d" % (-idx - 2) if idx <= -2 else ("ret_slot" if idx == -1 else "v%d" % idx)
    return "g%d" % idx


def pseudo(prog, client, func=None):
    """Expression-level reconstruction of the stack code: operand pushes
    become expressions, assign/clear become statements, the save / sp +N /
    store_arg / native|call / sp -N / restore / push_ret_int pattern becomes
    a call. Control flow stays as labels and gotos."""
    ch = chain(client) if client else None
    labels = {}
    for o, n in prog.roots().items():
        labels.setdefault(o, n)
    for o in prog.dead_functions():
        labels.setdefault(o, "dead_%04x" % o)
    for ins in prog.insns:
        for t in ins.targets:
            labels.setdefault(t, "L_%04x" % t)
    out = []
    stack = []
    saved = []
    frames = []
    pending = None
    entered = False
    insns = prog.insns
    for k, ins in enumerate(insns):
        if ins.off in labels:
            name = labels[ins.off]
            if not name.startswith("L_"):
                out.append("")
                out.append("%s:" % name)
                stack, saved, frames, pending = [], [], [], None
            else:
                out.append("  %s:" % name)
        n = ins.name
        d = prog.data
        if ins.op in (0, 1):
            stack.append(ins.args)
        elif ins.op in (2, 3, 4, 5, 51, 52):
            idx = s16(d, ins.off + 4)
            scope = "local" if ins.op in (2, 4, 51) else "global"
            v = var_name(scope, idx)
            if ins.op in (4, 5):
                v = "*" + v
            elif ins.op in (51, 52):
                v = "&" + v
            stack.append(v)
        elif ins.op == 53:
            stack.append('"%s"' % ins.text.decode("latin-1").encode("unicode_escape").decode("ascii"))
        elif n in BINSYM:
            b = stack.pop() if stack else "?"
            a = stack.pop() if stack else "?"
            stack.append("(%s %s %s)" % (a, BINSYM[n], b))
        elif n == "not":
            stack.append("!%s" % (stack.pop() if stack else "?"))
        elif n in ("to_int", "to_float"):
            stack.append("(%s)%s" % (n[3:], stack.pop() if stack else "?"))
        elif n == "assign":
            src = stack.pop() if stack else "?"
            dst = stack.pop() if stack else "?"
            stack.append("%s = %s" % (dst, src))
        elif n == "clear":
            for e in stack:
                out.append("    %s;" % e)
            stack = []
        elif n == "enter":
            entered = True
        elif n == "sp":
            v = s16(d, ins.off + 2)
            if entered and not saved:
                if v > 0:
                    out.append("    locals v0..v%d;" % (v - 1))
            elif v > 0 and frames is not None and saved and len(frames) < len(saved):
                frames.append([None] * v)
            entered = False
            continue
        elif n == "save":
            saved.append(stack)
            stack = []
        elif n == "store_arg":
            off = s16(d, ins.off + 2)
            e = stack.pop() if stack else "?"
            if frames:
                fr = frames[-1]
                if 0 < -off <= len(fr):
                    fr[-off - 1] = e
        elif n in ("native", "call"):
            args = frames.pop() if frames and len(frames) == len(saved) else []
            argv = [a if a is not None else "?" for a in args]
            if n == "native":
                nat = ch.natives.get(ins.native) if ch else None
                fname = nat.name if nat else "native_0x%x" % ins.native
                if nat and nat.kind == "case" and not re.match(r"^[A-Za-z_]\w*$", fname):
                    # a0, a1, ... are the ReadArguments outputs: a0 is the
                    # slot store_arg -1 fills (ScriptVm_ReadArguments.c:17)
                    e = re.sub(r"\ba(\d+)\b", lambda m: argv[int(m.group(1))] if int(m.group(1)) < len(argv) else m.group(0), fname)
                    pending = "/*0x%x*/%s" % (ins.native, e)
                    continue
                pending = "/*0x%x*/%s(%s)" % (ins.native, fname, ", ".join(argv))
            else:
                fname = labels.get(ins.targets[0], "sub_%04x" % ins.targets[0])
                pending = "%s(%s)" % (fname, ", ".join(argv))
        elif n == "restore":
            stack = saved.pop() if saved else []
            nxt = insns[k + 1].name if k + 1 < len(insns) else ""
            if pending and nxt not in ("push_ret_int", "push_ret_float"):
                out.append("    %s;" % pending)
                pending = None
        elif n in ("push_ret_int", "push_ret_float"):
            stack.append(pending or "result")
            pending = None
        elif n in ("ret_int", "ret_float"):
            out.append("    return %s;" % (stack.pop() if stack else "?"))
        elif n == "leave":
            pass
        elif n == "return":
            prev = insns[k - 1].name if k else ""
            prev2 = insns[k - 2].name if k > 1 else ""
            if not (prev == "leave" and prev2 in ("ret_int", "ret_float")):
                out.append("    return;")
        elif n in ("jz", "jnz"):
            c = stack.pop() if stack else "?"
            # ops 31-33, 36 clear the operand stack themselves
            # (ScriptVm_Run.c:111-125, 155): what is left is a statement
            for e in stack:
                out.append("    %s;" % e)
            t = labels.get(ins.targets[0], "0x%x" % ins.targets[0])
            out.append("    if (%s%s) goto %s;" % ("!" if n == "jz" else "", c, t))
            stack = []
        elif n == "jmp":
            for e in stack:
                out.append("    %s;" % e)
            out.append("    goto %s;" % labels.get(ins.targets[0], "0x%x" % ins.targets[0]))
            stack = []
        elif n == "switch":
            c = stack.pop() if stack else "?"
            for e in stack:
                out.append("    %s;" % e)
            out.append("    switch (%s) { %s }" % (c, " ".join(
                "case %d: goto %s;" % (v, labels.get(t, "0x%x" % t)) for v, t in ins.args)))
            stack = []
        elif n == "loop_set":
            out.append("    loop = %s;" % (stack.pop() if stack else "?"))
        elif n == "loop":
            for e in stack:
                out.append("    %s;" % e)
            stack = []
            out.append("    if (--loop != 0) goto %s;" % labels.get(ins.targets[0], "0x%x" % ins.targets[0]))
        elif n == "loop_push":
            out.append("    push(loop);")
        elif n == "loop_pop":
            out.append("    loop = pop();")
        entered = entered and n == "enter"
    text = "\n".join(out) + "\n"
    if func is not None:
        want = ("fn_%s:" % func) if not str(func).startswith(("sub_", "dead_", "entry")) else "%s:" % func
        lines = text.split("\n")
        try:
            i = lines.index(want)
        except ValueError:
            return ""
        j = i + 1
        while j < len(lines) and not (lines[j].endswith(":") and not lines[j].startswith(" ")):
            j += 1
        return "\n".join(lines[i:j]) + "\n"
    return text


def find_program(spec):
    for ent in programs():
        if spec in (ent["slot"], ent["name"], "0x%x" % ent["off"]) or ent["name"] and ent["name"].endswith("/" + spec):
            return ent
    return None


# ---------------------------------------------------------------------------
# Listing
# ---------------------------------------------------------------------------
_CHAINS = {}


def chain(client):
    if client not in _CHAINS:
        _CHAINS[client] = Chain(CLIENTS[client][0]) if client else None
    return _CHAINS[client]


def listing(prog, client):
    ch = chain(client) if client else None
    roots = prog.roots()
    labels = {}
    for o, n in roots.items():
        labels.setdefault(o, n)
    for o in prog.dead_functions():
        labels.setdefault(o, "dead_%04x" % o)
    for ins in prog.insns:
        for t in ins.targets:
            labels.setdefault(t, "L_%04x" % t)
    argc = prog.native_argc()
    out = []
    out.append("; %s  client=%s callback=%s" % (prog.name, client, CLIENTS[client][0] if client else "?"))
    out.append(".program globals=%d entry=%s" % (prog.nglobals, labels.get(prog.entry, "0x%x" % prog.entry)))
    for fid, o, gt, lt in prog.funcs:
        out.append(".function %d %s %s %s" % (
            fid, labels[o], "-" if gt == 0xFFFF else gt, "-" if lt == 0xFFFF else lt))
    reach = prog.reachable()
    for ins in prog.insns:
        if ins.off in labels:
            out.append("")
            out.append("%s:" % labels[ins.off])
        a = ins.args
        if ins.op in BRANCH_OPS:
            a = labels.get(ins.targets[0], "0x%x" % ins.targets[0])
        elif ins.op == 34:
            a = ", ".join("%d->%s" % (v, labels.get(t, "0x%x" % t)) for v, t in ins.args)
        elif ins.op == 49:
            nat = ch.natives.get(ins.native) if ch else None
            a = "0x%03x %s" % (ins.native, nat.name if nat else "<unresolved>")
            cn = argc.get(ins.off, 0)
            a += "  ; args=%d" % cn
            if nat is not None and nat.argc is not None and nat.argc != cn:
                a += " (C reads %d)" % nat.argc
        elif ins.op == 53:
            a = json.dumps(ins.text.decode("latin-1"))
        elif ins.op == 1:
            value = f32(prog.data, ins.off + 4)
            a = "bits:0x%08x" % u32(prog.data, ins.off + 4) if math.isnan(value) else repr(value)
        annotations = []
        if ins.pad:
            annotations.append("@pad=%d" % ins.pad)
        if ins.unused:
            annotations.append("@unused=0x%x" % ins.unused)
        if ins.op == 34 and prog.data[ins.off + 1] != (ins.length & 0xFF):
            annotations.append("@switch_byte=0x%x" % prog.data[ins.off + 1])
        if ins.op == 48:
            a += "  ; args=%d" % argc.get(ins.off, 0)
        if annotations:
            if ins.op not in (48, 49):
                a += "  ;"
            a += " " + " ".join(annotations)
        mark = " " if ins.off in reach else "u"
        out.append("  %04x%s %-15s %s" % (ins.off, mark, ins.name, a))
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------
# Assembly
# ---------------------------------------------------------------------------
OPCODES = {name: op for op, (name, _) in OPS.items()}
BRANCH_OPS = {31, 32, 33, 36, 48}
VAR_OPS = {2, 3, 4, 5, 51, 52}
TYPE_MODES = {name: mode for mode, name in VARTYPE.items()}
LISTING_OFFSET = re.compile(r"^[0-9a-f]{4,}u?\s+")
LABEL = re.compile(r"[A-Za-z_][A-Za-z_0-9]*")


def asm_instruction(line):
    """Encode an instruction and record its unresolved relative operands."""
    name, *args = LISTING_OFFSET.sub("", line).split(None, 1)
    op = OPCODES.get(name)
    if op is None:
        raise ValueError("unknown instruction %s" % name)
    operand = args[0].strip() if args else ""
    if op == 53:
        value, end = json.JSONDecoder().raw_decode(operand)
        if not isinstance(value, str) or "\0" in value:
            raise ValueError("push_string expects a quoted byte string without NUL")
        body = value.encode("latin-1") + b"\0"
        operand = operand[end:].strip()
        if operand and not operand.startswith(";"):
            raise ValueError("unexpected text after push_string")
    operand, _, comment = operand.partition(";")
    operand = operand.strip()
    fields = {key: int(value, 0) for key, value in re.findall(r"(?<!\S)@(\w+)=(\S+)", comment)}
    pad = fields.pop("pad", 0)
    refs = []
    if op in (0, 1, 48) or op in VAR_OPS:
        prefix = struct.pack("<H", fields.pop("unused", 0))
    if op == 0:
        body = prefix + struct.pack("<i", int(operand, 0))
    elif op == 1:
        if operand.startswith("bits:"):
            body = prefix + struct.pack("<I", int(operand[5:], 0))
        else:
            body = prefix + struct.pack("<f", float(operand))
    elif op in VAR_OPS:
        scope = "local" if op in (2, 4, 51) else "global"
        if op in (51, 52):
            scope = "&" + scope
        var = re.fullmatch(r"%s\[([^\]]+)\]:(\S+)" % scope, operand)
        if var is None:
            raise ValueError("%s expects %s[index]:type" % (name, scope))
        index, mode = var.groups()
        mode = int(mode[4:], 0) if mode.startswith("mode") else TYPE_MODES[mode]
        body = prefix + struct.pack("<hh", int(index, 0), mode)
    elif op in (28, 50):
        body = struct.pack("<h", int(operand, 0))
    elif op in BRANCH_OPS:
        if op == 48:
            body = prefix + bytes(4)
            refs.append((4, "<i", operand))
        else:
            body = bytes(2)
            refs.append((2, "<h", operand))
    elif op == 49:
        body = struct.pack("<H", int(operand.split(None, 1)[0], 0))
    elif op == 34:
        cases = operand.split(",") if operand else []
        body = bytearray(struct.pack("<h", len(cases)))
        for case in cases:
            value, target = case.split("->")
            refs.append((len(body) + 6, "<i", target.strip()))
            body.extend(struct.pack("<ii", int(value.strip(), 0), 0))
    elif op != 53:
        if operand:
            raise ValueError("%s takes no operands" % name)
        body = b""
    length = 2 + len(body) + pad
    if pad < 0 or (op == 34 and pad) or (op != 34 and length > 255):
        raise ValueError("invalid instruction padding")
    length_byte = fields.pop("switch_byte", length & 0xFF) if op == 34 else length
    if fields:
        raise ValueError("unexpected annotation @%s" % next(iter(fields)))
    return bytearray(struct.pack("<bB", op, length_byte) + body + bytes(pad)), refs


def assemble(text):
    """Assemble a listing without consulting the ROM or native symbol names."""
    header = None
    funcs = []
    source = []
    for line_no, line in enumerate(text.splitlines(), 1):
        line = line.strip()
        if not line or line.startswith(";"):
            continue
        if line.startswith("."):
            directive = line.partition(";")[0].split()
            if directive[0] == ".program" and len(directive) == 3 and header is None:
                if directive[1].startswith("globals=") and directive[2].startswith("entry="):
                    header = (line_no, directive[1][8:], directive[2][6:])
                    continue
            if directive[0] == ".function" and len(directive) == 5:
                funcs.append((line_no, *directive[1:]))
                continue
            raise ValueError("line %d: invalid or duplicate directive" % line_no)
        source.append((line_no, line))
    if header is None:
        raise ValueError("missing .program globals=N entry=LABEL")
    aligned = {row[2] for row in funcs}
    start = (HEADER_SIZE + 8 * len(funcs) + 15) & ~15
    pc = start
    labels = {}
    pending = []
    code = []
    for line_no, line in source:
        label = line.partition(";")[0].rstrip()
        if label.endswith(":") and LABEL.fullmatch(label[:-1]):
            pending.append((line_no, label[:-1]))
            continue
        try:
            data, refs = asm_instruction(line)
        except (ValueError, KeyError, IndexError, OverflowError, struct.error) as exc:
            raise ValueError("line %d: invalid instruction %r (%s)" % (line_no, line, exc)) from None
        if pc % 16 and any(name in aligned for _, name in pending):
            pad = -pc % 16
            prev = code[-1][2]
            if prev[0] != 34 and len(prev) + pad <= 255:
                prev[1] += pad
                prev.extend(bytes(pad))
            else:
                # Switch length is set by its case count, so use a separate nop.
                if pad == 1:
                    pad += 16
                code.append((line_no, pc, bytearray([255, pad]) + bytes(pad - 2), []))
            pc += pad
        for label_line, name in pending:
            if name in labels:
                raise ValueError("line %d: duplicate label %s" % (label_line, name))
            labels[name] = pc
        pending.clear()
        code.append((line_no, pc, data, refs))
        pc += len(data)
    if pending:
        raise ValueError("line %d: label has no instruction" % pending[0][0])

    def target(name):
        if name in labels:
            return labels[name]
        try:
            return int(name, 0)
        except ValueError:
            raise ValueError("unknown target %r" % name) from None

    def tree_index(value):
        return 0xFFFF if value == "-" else int(value, 0)

    table = bytearray()
    line_no, globals_count, entry = header
    try:
        result = bytearray(struct.pack("<HHIII", len(funcs), int(globals_count, 0), start, pc, target(entry)))
        for line_no, fid, name, greater, lesser in funcs:
            off = target(name)
            if off % 16:
                raise ValueError("function target %s must be 16-byte aligned" % name)
            table.extend(struct.pack("<HHHH", int(fid, 0), off >> 4, tree_index(greater), tree_index(lesser)))
        result.extend(table)
        result.extend(bytes(start - len(result)))
        for line_no, off, data, refs in code:
            for pos, fmt, name in refs:
                struct.pack_into(fmt, data, pos, target(name) - off)
            result.extend(data)
    except (ValueError, struct.error) as exc:
        raise ValueError("line %d: %s" % (line_no, exc)) from None

    prog = Program(result).sweep()
    errors = prog.errors + prog.check_targets() + prog.check_tree()
    if prog.entry != 0 and prog.entry not in prog.by_off:
        errors.append("entry 0x%x is outside the instruction stream" % prog.entry)
    if errors:
        raise ValueError("; ".join(errors[:4]))
    return bytes(result)


# ---------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------
def cmd_natives(args):
    clients = args or list(CLIENTS)
    for c in clients:
        if c not in CLIENTS:
            print("unknown client %s (one of %s)" % (c, ", ".join(CLIENTS)))
            return 2
        ch = chain(c)
        print("== %s: callback %s" % (c, CLIENTS[c][0]))
        for l in ch.layers:
            if l[1] == "table":
                print("   %s: table %s, first %d entries (%s)" % (l[0], l[2], l[3], l[4]))
            elif l[1] == "switch":
                print("   %s: switch, %d case ids, id offset 0x%x (%s)" % (l[0], len(l[3]), l[2], l[4]))
            elif l[1] == "fallback":
                print("   %s: falls back to %s (%s)" % (l[0], l[2], l[3]))
            elif l[1] == "terminal":
                print("   %s: end of chain (%s)" % (l[0], l[2]))
            elif l[1] == "missing":
                print("   %s: definition not found" % l[2])
        for sym, lit, n, where in ch.table_counts():
            flag = "" if n is None or lit <= n else "  ** literal exceeds array"
            print("   table %s: literal %d, array %s%s" % (sym, lit, n, flag))
        for nid in sorted(ch.natives):
            nat = ch.natives[nid]
            print("   0x%03x %-55s args=%-4s %s  [%s]" % (
                nid, nat.name, "?" if nat.argc is None else nat.argc, nat.where, nat.layer))
        for alt in ALT_CALLBACKS.get(c, []):
            a = Chain(alt)
            print("   (also bound: %s, %d ids)" % (alt, len(a.natives)))
    return 0


def cmd_list(args):
    for ent in programs():
        prog = Program(ent["data"], ent["name"] or "?")
        cl = client_of(ent["name"] or "")
        extra = ""
        if ent["evidence"] == "family" and len(ent["candidates"]) > 1:
            extra = " (+%d other family paths)" % (len(ent["candidates"]) - 1)
        print("%-7s off=0x%07x size=0x%05x fn=%3d  %-36s %-7s %s%s" % (
            ent["slot"], ent["off"], ent["size"], prog.nfunc, ent["name"] or "-",
            ent["evidence"], cl or "-", extra))
    return 0


def safe(name):
    return re.sub(r"[^A-Za-z0-9_.-]", "_", name)


def cmd_dis(args):
    if not args:
        print("usage: scriptvm.py dis NAME|SLOT [-o FILE]")
        return 2
    ent = find_program(args[0])
    if ent is None:
        print("no program %s" % args[0])
        return 1
    prog = Program(ent["data"], ent["name"] or ent["slot"]).sweep()
    text = listing(prog, client_of(ent["name"] or ""))
    if "-o" in args:
        open(args[args.index("-o") + 1], "w").write(text)
    else:
        sys.stdout.write(text)
    return 0 if not prog.errors else 1


def cmd_asm(args):
    parser = argparse.ArgumentParser(prog="scriptvm.py asm")
    parser.add_argument("listing", help="dis listing, or - for stdin")
    parser.add_argument("-o", "--output", default="-", help="output .sbn, or - for stdout")
    options = parser.parse_args(args)
    try:
        if options.listing == "-":
            text = sys.stdin.read()
        else:
            with open(options.listing, encoding="utf-8") as f:
                text = f.read()
        data = assemble(text)
        if options.output == "-":
            sys.stdout.buffer.write(data)
        else:
            with open(options.output, "wb") as f:
                f.write(data)
    except (ValueError, OSError) as exc:
        print("%s: %s" % (options.listing, exc), file=sys.stderr)
        return 1
    return 0


def selected(args):
    want = None
    if "--client" in args:
        want = args[args.index("--client") + 1]
    for ent in programs():
        cl = client_of(ent["name"] or "")
        if want and cl != want:
            continue
        yield ent, cl


def cmd_dump(args):
    os.makedirs(OUTDIR, exist_ok=True)
    n = 0
    for ent, cl in selected(args):
        prog = Program(ent["data"], ent["name"] or ent["slot"]).sweep()
        fn = safe(ent["name"] or "slot_" + ent["slot"]) + ".txt"
        open(os.path.join(OUTDIR, fn), "w").write(listing(prog, cl))
        n += 1
    print("wrote %d listings to %s" % (n, os.path.relpath(OUTDIR, ROOT)))
    return 0


def cmd_check(args):
    tot = Counter()
    fails = 0
    per_client = defaultdict(Counter)
    unresolved = defaultdict(Counter)
    unnamed = []
    for ent, cl in selected(args):
        prog = Program(ent["data"], ent["name"] or ent["slot"])
        errs = prog.check_header()
        prog.sweep()
        errs += prog.errors + prog.check_targets() + prog.check_tree()
        nbytes = len(ent["data"])
        accounted = sum(v for k, v in prog.cover.items() if k not in ("unswept",))
        if accounted != nbytes:
            errs.append("bytes accounted %d of %d" % (accounted, nbytes))
        if not errs:
            try:
                rebuilt = assemble(listing(prog, cl))
                if rebuilt != prog.data:
                    errs.append("dis -> asm differs from the original bytes")
                else:
                    tot["round_tripped"] += 1
            except ValueError as exc:
                errs.append("dis -> asm failed: %s" % exc)
        ch = chain(cl) if cl else None
        reach = prog.reachable()
        nat_bad = 0
        for ins in prog.insns:
            if ins.op == 49:
                tot["native_calls"] += 1
                if ch is None or ins.native not in ch.natives:
                    nat_bad += 1
                    unresolved[cl][ins.native] += 1
        if cl is None:
            ids = set(i.native for i in prog.insns if i.op == 49)
            fits = [c for c in CLIENTS if ids <= set(chain(c).natives)]
            unnamed.append((ent["slot"], len(ids), fits, sorted(ids - set().union(*[set(chain(c).natives) for c in CLIENTS]))))
        elif nat_bad:
            errs.append("%d native calls not resolved by the %s chain" % (nat_bad, cl))
        c = per_client[cl or "-"]
        c["files"] += 1
        c["bytes"] += nbytes
        c["insns"] += len(prog.insns)
        c["unreachable"] += len(prog.insns) - len(reach)
        c["dead_functions"] += len(prog.dead_functions())
        c["natives"] += sum(1 for i in prog.insns if i.op == 49)
        c["unresolved"] += nat_bad
        c["failed"] += 1 if errs else 0
        for k, v in prog.cover.items():
            tot["bytes_" + k] += v
        tot["files"] += 1
        tot["bytes"] += nbytes
        tot["insns"] += len(prog.insns)
        tot["branch_targets"] += sum(len(i.targets) for i in prog.insns)
        if errs:
            fails += 1
            print("FAIL %s (%s): %s" % (ent["name"] or ent["slot"], ent["slot"], "; ".join(errs[:4])))
    print("client          files   bytes  insns  unreach deadfn  natives  unresolved  failed")
    for cl in sorted(per_client):
        c = per_client[cl]
        print("%-14s %6d %7d %6d %8d %6d %8d %11d %7d" % (
            cl, c["files"], c["bytes"], c["insns"], c["unreachable"], c["dead_functions"],
            c["natives"], c["unresolved"], c["failed"]))
    print("total: %d files, %d bytes (header %d, function table %d, table padding %d, code %d,"
          " instruction padding %d), %d instructions, %d branch targets, %d native calls"
          % (tot["files"], tot["bytes"], tot["bytes_header"], tot["bytes_function_table"],
             tot["bytes_table_padding"], tot["bytes_code"], tot["bytes_insn_padding"],
             tot["insns"], tot["branch_targets"], tot["native_calls"]))
    for cl, cnt in sorted(unresolved.items(), key=lambda x: str(x[0])):
        if cl is None:
            continue
        print("unresolved in %s: %s" % (cl, " ".join("0x%x(%d)" % kv for kv in sorted(cnt.items()))))
    for slot, n, fits, none in unnamed:
        print("unnamed %s: %d distinct native ids; every id resolved by: %s%s" % (
            slot, n, ", ".join(fits) or "no client",
            "; in no chain: " + " ".join("0x%x" % x for x in none) if none else ""))
    print("dis -> asm: %d/%d programs byte-identical" % (tot["round_tripped"], tot["files"]))
    print("%s: %d failing" % ("FAIL" if fails else "OK", fails))
    return 1 if fails else 0


def cmd_pseudo(args):
    if not args:
        print("usage: scriptvm.py pseudo NAME|SLOT [FUNCTION_ID]")
        return 2
    ent = find_program(args[0])
    if ent is None:
        print("no program %s" % args[0])
        return 1
    prog = Program(ent["data"], ent["name"] or ent["slot"]).sweep()
    sys.stdout.write(pseudo(prog, client_of(ent["name"] or ""), args[1] if len(args) > 1 else None))
    return 0


def cmd_args(args):
    mism = Counter()
    seen = Counter()
    for ent, cl in selected(args):
        if cl is None:
            continue
        prog = Program(ent["data"], ent["name"] or ent["slot"]).sweep()
        ch = chain(cl)
        argc = prog.native_argc()
        for ins in prog.insns:
            if ins.op != 49:
                continue
            nat = ch.natives.get(ins.native)
            if nat is None or nat.argc is None:
                continue
            seen[(cl, ins.native)] += 1
            if nat.argc != argc.get(ins.off, 0):
                mism[(cl, ins.native, nat.name, nat.argc, argc.get(ins.off, 0))] += 1
    print("%d (client, native) pairs with a C argument count; %d call sites"
          % (len(seen), sum(seen.values())))
    for (cl, nid, name, c, b), n in sorted(mism.items()):
        print("mismatch %s 0x%x %s: C reads %d, bytecode passes %d (%d sites)" % (cl, nid, name, c, b, n))
    print("%d mismatching (client, native, count) groups" % len(mism))
    return 0


def main(argv):
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmds = {"natives": cmd_natives, "list": cmd_list, "dis": cmd_dis, "asm": cmd_asm,
            "dump": cmd_dump, "check": cmd_check, "args": cmd_args, "pseudo": cmd_pseudo}
    if argv[0] not in cmds:
        print(__doc__)
        return 2
    return cmds[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
