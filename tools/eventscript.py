#!/usr/bin/env python3
"""Disassembler for the game's event-script opcode VM and its event files.

The event VM is a fixed-length opcode machine, separate from the stack
ScriptVm (tools/scriptvm.py). EventScript_RunUntilYield
(src/main/EventScriptDispatch.c:3-14) reads a u16 opcode at
programBase + commandOffset, calls gEventScriptOpcodeHandlers[opcode].handler
and adds gEventScriptOpcodeTable[opcode].byteLength while the handler
returns 0x10. The opcode -> (byteLength, handler) table is parsed from
src/main/EventScriptOpcodeTable.c on every run and every handler's operand
reads are derived from its matched C, so renames in src/ flow through.
docs/formats/eventscript.md documents the format.

    eventscript.py opcodes [--markdown]   opcode table: length, handler, operands, statuses
    eventscript.py list                   every ev_all / btscr_all entry with its layout
    eventscript.py dis N [-o F]           listing of ev_all entry N (btscr:N for the
                                          ScriptVm program in btscr_all entry N)
    eventscript.py dump                   every listing to build/scripts/eventscript/
    eventscript.py check                  acceptance; exit 1 on any failure

Files are read through tools/ffta2fs.py; see load_ffta2fs(). Listings contain game data and go under
build/ only.
"""

import os
import re
import struct
import sys
from collections import Counter, OrderedDict

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
SRC = os.path.join(ROOT, "src")
TABLE_SRC = os.path.join(SRC, "main", "EventScriptOpcodeTable.c")
OUTDIR = os.path.join(ROOT, "build", "scripts", "eventscript")

if TOOLS not in sys.path:
    sys.path.insert(0, TOOLS)
import scriptvm  # noqa: E402

# Path symbols the loaders use (EventScriptArchiveResources.c:48-51,
# EventScriptArchiveResources.c:162,173); literal fallbacks when extract/ is absent.
PATH_SYMS = OrderedDict([
    ("ev_idx", ("gEventAllRomIndexPath", "event/rom/ev_all_rom.idx")),
    ("ev_pak", ("gEventAllPakPath", "event/rom/ev_all.pak")),
    ("bt_idx", ("gBtScrAllRomIndexPath", "event/rom/btscr_all_rom.idx")),
    ("bt_pak", ("gBtScrAllPakPath", "event/rom/btscr_all.pak")),
])

HEADER_SIZE = 0x10          # base[0..3], EventScriptArchiveResources.c:106-110
ABSENT_SIZE = 4             # EventScriptArchiveResources.c:164-167
CONTINUE = 0x10             # EventScriptDispatch.c:12
CTYPES = ("s8", "u8", "s16", "u16", "s32", "u32", "int", "BOOL")
WIDTH = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "int": 4, "BOOL": 4}


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def sval(v, ctype):
    """Value of the raw little-endian field V after the C type CTYPE."""
    w = WIDTH.get(ctype, 4)
    v &= (1 << (8 * w)) - 1
    if ctype.startswith("s") or ctype == "int":
        if v >= 1 << (8 * w - 1):
            v -= 1 << (8 * w)
    return v


# ---------------------------------------------------------------------------
# C source
# ---------------------------------------------------------------------------
def strip_comments(t):
    """Blank comments, keeping every newline so offsets map to lines."""
    return re.sub(r"//[^\n]*|/\*.*?\*/",
                  lambda m: re.sub(r"[^\n]", " ", m.group()), t, flags=re.S)


class Source(object):
    """One C file: text without comments, line lookup, function bodies."""

    def __init__(self, text, path):
        self.path = path
        self.text = strip_comments(text)
        self.rel = os.path.relpath(path, ROOT) if os.path.isabs(path) else path

    def line(self, pos):
        return self.text.count("\n", 0, pos) + 1

    def where(self, pos):
        return "%s:%d" % (self.rel, self.line(pos))

    def function(self, name):
        """(params, body start, body end) of NAME's definition, or None."""
        for m in scriptvm.DEF_RE.finditer(self.text):
            if m.group(1) != name:
                continue
            ob = m.end() - 1
            cb = scriptvm.match_brace(self.text, ob)
            if cb < 0:
                return None
            params = []
            self.param_decls = getattr(self, "param_decls", {})
            for p in m.group(2).split(","):
                mm = re.search(r"(\w+)\s*(\[[^\]]*\])?$", p.strip())
                params.append(mm.group(1) if mm else p.strip())
                self.param_decls[(name, params[-1])] = p.strip()
            return params, ob, cb + 1, m.start()
        return None

    def struct_layout(self, tname):
        """{member: (offset, C type)} of a typedef struct TNAME made of plain
        scalar members (no bitfields), with natural alignment; None if the
        struct is not that simple."""
        m = re.search(r"typedef\s+struct\s*\w*\s*\{([^{}]*)\}\s*%s\s*;" % re.escape(tname), self.text)
        if not m:
            return None
        sizes = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "BOOL": 4, "int": 4}
        out, off = {}, 0
        for decl in m.group(1).split(";"):
            decl = decl.strip()
            if not decl:
                continue
            if ":" in decl:
                return None
            dm = re.match(r"(?:const\s+)?(\w+)\s+(.*)$", decl, re.S)
            if not dm:
                return None
            t, names = dm.group(1), dm.group(2)
            for nm in names.split(","):
                nm = nm.strip()
                ptr = nm.startswith("*")
                nm = nm.lstrip("* ")
                am = re.match(r"(\w+)\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?$", nm)
                if not am:
                    return None
                size = 4 if ptr else sizes.get(t)
                if size is None:
                    return None
                off = (off + size - 1) // size * size
                count = int(am.group(2), 0) if am.group(2) else 1
                out[am.group(1)] = (off, None if ptr or count > 1 else t)
                off += size * count
        return out

    def extern_params(self, name):
        """Parameter C types of an extern prototype of NAME in this file."""
        m = re.search(r"\b%s\s*\(([^;{}()]*)\)\s*;" % re.escape(name), self.text)
        if not m:
            return None
        out = []
        for p in m.group(1).split(","):
            tm = re.match(r"\s*(?:const\s+)?(\w+)", p)
            out.append(tm.group(1) if tm and "*" not in p else None)
        return out


class SourceSet(object):
    """Locates function definitions: scriptvm.cindex() for the file, then the
    file itself (re-read with newline-preserving comment stripping)."""

    def __init__(self, extra=None, fallback=True):
        self.extra = extra or {}
        self.fallback = fallback
        self._files = {}

    def source_of(self, name):
        if name in self.extra:
            return self.extra[name]
        if not self.fallback:
            return None
        funcs, _ = scriptvm.cindex()
        f = funcs.get(name)
        if f is None:
            return None
        if f.path not in self._files:
            try:
                self._files[f.path] = Source(open(f.path, encoding="latin-1").read(), f.path)
            except OSError:
                return None
        return self._files[f.path]


# ---------------------------------------------------------------------------
# Opcode table
# ---------------------------------------------------------------------------
class Opcode(object):
    def __init__(self, op, length, handler, where):
        self.op, self.length, self.handler, self.where = op, length, handler, where
        self.info = None

    @property
    def name(self):
        return short_name(self.handler)


def short_name(handler):
    for p in ("EventScript_Op", "EventScript_"):
        if handler.startswith(p):
            return handler[len(p):]
    return handler


def parse_table(text, path=TABLE_SRC):
    """gEventScriptOpcodeTable[] entries in order; opcode = array index
    (EventScriptDispatch.c:9-11 indexes the table by the opcode)."""
    src = Source(text, path)
    m = re.search(r"gEventScriptOpcodeTable\s*\[\s*\]\s*=\s*\{", src.text)
    if not m:
        raise ValueError("gEventScriptOpcodeTable not found in %s" % path)
    end = scriptvm.match_brace(src.text, m.end() - 1)
    out = []
    for e in re.finditer(r"\{\s*(0x[0-9a-fA-F]+|\d+)\s*,\s*(\w+)\s*\}", src.text[m.end():end]):
        pos = m.end() + e.start()
        out.append(Opcode(len(out), int(e.group(1), 0), e.group(2), src.where(pos)))
    return out


# ---------------------------------------------------------------------------
# Handler analysis: which command bytes a handler reads and how
# ---------------------------------------------------------------------------
class Read(object):
    """One read of the command: bytes OFF..OFF+SIZE-1 as CTYPE."""

    def __init__(self, off, size, ctype, where, via=None, bits=False, uses=None):
        self.off, self.size, self.ctype, self.where = off, size, ctype, where
        self.via, self.bits = via, bits
        self.uses = uses or []   # (callee, argument index)
        self.opcode = False      # a read of the opcode itself (bytes 0-1)

    def key(self):
        return (self.off, self.size)

    def text(self):
        t = "[%d]%s" % (self.off, self.ctype)
        if self.size > WIDTH.get(self.ctype, self.size):
            t = "[%d]%s(of %d bytes)" % (self.off, self.ctype, self.size)
        if self.bits:
            t += " bits"
        return t


class HandlerInfo(object):
    def __init__(self, name):
        self.name = name
        self.where = None
        self.reads = []
        self.returns = set()         # constant statuses
        self.computed_return = False
        self.flow = []               # (kind, field Read or None, where, note)
        self.notes = []
        self.implicit = []           # callees reached through r0/r1 pass-through
        self.missing = False

    def fields(self):
        """Non-overlapping display fields, widest read first at each byte."""
        best = {}
        for r in self.reads:
            if r.opcode:
                continue
            k = r.key()
            if k not in best or (r.ctype[0] == "s" and best[k].ctype[0] != "s"):
                best[k] = r
        chosen, used = [], set()
        for r in sorted(best.values(), key=lambda r: (r.off, -r.size)):
            span = set(range(r.off, r.off + r.size))
            if span & used:
                continue
            used |= span
            chosen.append(r)
        return chosen

    def read_bytes(self):
        s = set()
        for r in self.reads:
            if not r.opcode:
                s.update(range(r.off, r.off + r.size))
        return s


TOKEN_RE = re.compile(r"\x01(\d+)\x02")


class Analyzer(object):
    """Derives operand reads, statuses and control flow from handler C."""

    def __init__(self, sources):
        self.sources = sources
        self.cache = {}

    def handler(self, name):
        if name not in self.cache:
            info = HandlerInfo(name)
            self.cache[name] = info
            self._analyze(info, name, 1, 0, None, 0)
            self._statuses(info, name)
        return self.cache[name]

    # -- statuses -----------------------------------------------------------
    def _statuses(self, info, name):
        src = self.sources.source_of(name)
        if src is None:
            return
        consts, computed = self._returns(src, name, 0)
        info.returns |= consts
        info.computed_return = computed

    def _returns(self, src, name, depth):
        """(constant statuses, computed?) of NAME. `return v;` where every
        assignment of v is a call to a C function counts that function's
        constant returns (one level)."""
        fn = src.function(name)
        if fn is None:
            return set(), True
        _, a, b, _ = fn
        body = src.text[a:b]
        consts, computed = set(), False
        num = r"^(0x[0-9a-fA-F]+|\d+)$"
        for m in re.finditer(r"\breturn\b([^;]*);", body):
            e = m.group(1).strip()
            if re.match(num, e):
                consts.add(int(e, 0))
                continue
            ok = False
            if re.match(r"^\w+$", e) and depth == 0:
                # the last assignment before this return
                rhs = [x.group(1).strip() for x in re.finditer(r"\b%s\s*=(?!=)\s*([^;]*);" % re.escape(e), body)
                       if x.end() <= m.start()][-1:]
                calls = [re.match(r"^(\w+)\s*\(", x) for x in rhs]
                if rhs and all(calls):
                    sub = set()
                    ok = True
                    for c in calls:
                        cs = self.sources.source_of(c.group(1))
                        if cs is None:
                            ok = False
                            break
                        k, comp = self._returns(cs, c.group(1), depth + 1)
                        if comp:
                            ok = False
                            break
                        sub |= k
                    if ok:
                        consts |= sub
            if not ok:
                computed = True
        return consts, computed

    # -- operand reads ------------------------------------------------------
    def _aliases(self, body, param, base):
        """[(name, base offset, valid from, valid to)]: the command pointer
        parameter and the locals assigned from it (possibly cast or offset),
        each valid until the local is reassigned a non-pointer value."""
        out = [(param, base, 0, len(body))]
        names = {param: base}
        asg = re.compile(r"\b(\w+)\s*=(?!=)\s*([^;]*);")
        changed = True
        while changed:
            changed = False
            for m in asg.finditer(body):
                lhs, rhs = m.group(1), m.group(2).strip()
                rr = re.sub(r"^\((?:const\s+)?\w+\s*\**\s*\)\s*", "", rhs)
                mm = re.match(r"^(\w+)\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+))?$", rr)
                if mm and mm.group(1) in names and lhs not in names:
                    names[lhs] = names[mm.group(1)] + (int(mm.group(2), 0) if mm.group(2) else 0)
                    changed = True
        res = []
        for name, k in names.items():
            # assignment points of NAME, in order: (end position, is pointer)
            pts = []
            for m in asg.finditer(body):
                if m.group(1) != name:
                    continue
                rr = re.sub(r"^\((?:const\s+)?\w+\s*\**\s*\)\s*", "", m.group(2).strip())
                mm = re.match(r"^(\w+)\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+))?$", rr)
                pts.append((m.end(), bool(mm and mm.group(1) in names)))
            if name == param:
                cur, valid = 0, True
            else:
                cur, valid = None, False
            for end, isptr in pts:
                if valid and cur is not None:
                    res.append((name, k, cur, end))
                cur, valid = end, isptr
            if valid and cur is not None:
                res.append((name, k, cur, len(body)))
        return res

    def _analyze(self, info, name, pidx, base, via, depth):
        src = self.sources.source_of(name)
        if src is None:
            info.missing = True
            return
        fn = src.function(name)
        if fn is None:
            info.missing = True
            return
        params, a, b, start = fn
        if depth == 0:
            info.where = src.where(start)
        if pidx >= len(params):
            return
        body = src.text[a:b]
        ctx = params[0] if depth == 0 and params else None
        aliases = self._aliases(body, params[pidx], base)

        def alias_at(nm, pos):
            for n, k, lo, hi in aliases:
                if n == nm and lo <= pos < hi:
                    return k
            return None

        # Replace each byte or typed read with a token of the same length
        # (newlines kept), so positions in TEXT are positions in the body.
        toks = []
        text = body

        def tok(off, ctype, size, pos, match):
            toks.append([off, ctype, size, pos])
            t = "\x01%d\x02" % (len(toks) - 1)
            return t + "".join(c if c == "\n" else " " for c in match[len(t):])

        ty = "|".join(CTYPES)
        num = r"(0x[0-9a-fA-F]+|\d+)"
        # Member reads through a pointer to a plain struct typedef (the
        # parameter's declared type, e.g. `A *a` with `a->b6`).
        decl = getattr(src, "param_decls", {}).get((name, params[pidx]), "")
        dm = re.match(r"(?:const\s+)?(\w+)\s*\*\s*\w+$", decl)
        layout = src.struct_layout(dm.group(1)) if dm else None
        if layout:
            def mrep(m):
                mem = layout.get(m.group(1))
                k = alias_at(params[pidx], m.start())
                if mem is None or mem[1] is None or k is None:
                    return m.group(0)
                return tok(k + mem[0], mem[1], WIDTH[mem[1]], a + m.start(), m.group(0))
            text = re.sub(r"\b%s\s*->\s*(\w+)" % re.escape(params[pidx]), mrep, text)
        for al in sorted(set(x[0] for x in aliases), key=lambda x: -len(x)):
            ea = re.escape(al)
            pats = [
                (r"\*\s*\(\s*(?:const\s+)?(%s)\s*\*\s*\)\s*\(\s*%s\s*\+\s*%s\s*\)" % (ty, ea, num), "typed"),
                (r"\*\s*\(\s*(?:const\s+)?(%s)\s*\*\s*\)\s*%s\b" % (ty, ea), "typed0"),
                (r"\(\s*\(\s*(?:const\s+)?u8\s*\*\s*\)\s*%s\s*\)\s*\[\s*%s\s*\]" % (ea, num), "byte"),
                (r"\b%s\s*\[\s*%s\s*\]" % (ea, num), "byte"),
            ]
            for pat, kind in pats:
                def rep(m, kind=kind, al=al):
                    k = alias_at(al, m.start())
                    if k is None:
                        return m.group(0)
                    pos = a + m.start()
                    if kind == "typed":
                        t = m.group(1)
                        return tok(k + int(m.group(2), 0), t, WIDTH[t], pos, m.group(0))
                    if kind == "typed0":
                        t = m.group(1)
                        return tok(k, t, WIDTH[t], pos, m.group(0))
                    return tok(k + int(m.group(1), 0), "u8", 1, pos, m.group(0))
                text = re.sub(pat, rep, text)
        # Merge OR chains of consecutive bytes into one 16/32-bit read.
        T = r"\x01(\d+)\x02\s*"
        chain4 = re.compile(T + r"\|\s*\(\s*" + T + r"<<\s*8\s*\)\s*\|\s*\(\s*" + T +
                            r"<<\s*16\s*\)\s*\|\s*\(\s*" + T + r"<<\s*24\s*\)")
        chain2 = re.compile(T + r"\|\s*\(\s*" + T + r"<<\s*8\s*\)")
        for rx, n in ((chain4, 4), (chain2, 2)):
            def merge(m, n=n):
                ids = [int(g) for g in m.groups()]
                offs = [toks[i][0] for i in ids]
                if any(toks[i][1] != "u8" for i in ids) or offs != list(range(offs[0], offs[0] + n)):
                    return m.group(0)
                return tok(offs[0], "u16" if n == 2 else "u32", n, toks[ids[0]][3], m.group(0))
            text = rx.sub(merge, text)
        # The tokens left in TEXT are the reads.
        tokreads = {}
        for m in TOKEN_RE.finditer(text):
            i = int(m.group(1))
            off, ctype, size, pos = toks[i]
            ctype2, bits, uses = self._type_at(text, m.start(), m.end(), ctype, src)
            r = Read(off, size, ctype2, src.where(pos), via, bits, uses)
            if off < 2:
                r.opcode = True
            info.reads.append(r)
            tokreads[i] = r
            if depth == 0:
                self._flow_at(info, text, m.start(), r, ctx, src, a)
        if depth == 0 and ctx:
            self._flow_calls(info, text, src, a, ctx, tokreads)
        # A call with no C arguments as the first statement: r0/r1 still hold
        # the handler's (context, command) at the bl, so a callee defined
        # with two or more parameters receives the command (calling
        # convention; the C prototype hides it).
        m = re.match(r"\{\s*([A-Za-z_]\w*)\s*\(\s*\)\s*;", text)
        if m and pidx == 1 and base == 0 and depth < 2:
            csrc = self.sources.source_of(m.group(1))
            cfn = csrc.function(m.group(1)) if csrc else None
            if cfn and len(cfn[0]) >= 2:
                info.notes.append("%s() is called with no C arguments first thing at %s; r0/r1 pass the "
                                  "(context, command) through to its definition %s, whose reads are included (implicit)"
                                  % (m.group(1), src.where(a + m.start(1)), csrc.where(cfn[3])))
                info.implicit.append(m.group(1))
                self._analyze(info, m.group(1), 1, 0, m.group(1) + " (implicit)", depth + 1)
        # Pointer passed on: follow defined callees (two levels at most).
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", text):
            fname = m.group(1)
            if fname in scriptvm.KEYWORDS or fname in CTYPES:
                continue
            close = scriptvm.match_paren(text, m.end() - 1)
            if close < 0:
                continue
            args = scriptvm.split_args(text[m.end():close])
            p = m.end()
            for j, arg in enumerate(args):
                apos = p
                p += len(arg) + 1
                ar = re.sub(r"^\s*\((?:const\s+)?\w+\s*\**\s*\)\s*", "", arg).strip()
                mm = re.match(r"^(\w+)\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+))?$", ar)
                if not mm:
                    continue
                k = alias_at(mm.group(1), apos)
                if k is None:
                    continue
                k += int(mm.group(2), 0) if mm.group(2) else 0
                where = src.where(a + m.start())
                if self.sources.source_of(fname) is not None and depth < 2:
                    info.notes.append("command pointer +%d passed to %s (argument %d) at %s; its reads are included"
                                      % (k, fname, j, where))
                    self._analyze(info, fname, j, k, fname, depth + 1)
                else:
                    info.notes.append("command pointer +%d passed to %s (argument %d) at %s; not followed (no C body)"
                                      % (k, fname, j, where))
                    info.flow.append(("pointer", None, where, fname))

    def _type_at(self, text, s, e, ctype, src):
        """C type of the read whose token spans text[s:e]. A conversion (an
        explicit cast, the declared type of the variable it is assigned to or
        a cast of that variable where used, or the callee parameter it is
        passed as) counts only when it is no wider than the read: it then
        truncates or reinterprets the bytes. A wider conversion zero-extends
        and keeps the natural type (u8/u16/u32)."""
        before = text[max(0, s - 80):s]
        after = text[e:e + 40]
        bits = bool(re.match(r"\s*\)?\s*(>>|&)", after))
        uses = []
        call = _enclosing_call(text, s)
        if call:
            uses.append(call)
        ty = "|".join(CTYPES)

        def pick(t):
            if t in CTYPES and WIDTH[t] <= WIDTH[ctype]:
                return t
            return None

        m = re.search(r"\(\s*(%s)\s*\)\s*\(?\s*$" % ty, before)
        if m:
            return (pick(m.group(1)) or ctype), bits, uses
        m = re.search(r"(?:\b(%s)\s+)?\b(\w+)\s*=\s*\(?\s*$" % ty, before)
        if m and not re.search(r"[=!<>]=\s*\(?\s*$", before):
            var = m.group(2)
            uses.extend(_calls_with(text[e:], var))
            if m.group(1):
                decl = m.group(1)
            else:
                dm = re.search(r"\b(%s)\s+(?:[\w\s,*]*?,\s*)?%s\s*[,;=]" % (ty, re.escape(var)), text)
                decl = dm.group(1) if dm else None
            cm = re.search(r"\(\s*(%s)\s*\)\s*%s\b" % (ty, re.escape(var)), text[e:])
            if cm and pick(cm.group(1)):
                return pick(cm.group(1)), bits, uses
            if decl and pick(decl):
                return pick(decl), bits, uses
            return ctype, bits, uses
        if call:
            ptypes = src.extern_params(call[0])
            if ptypes and call[1] < len(ptypes) and pick(ptypes[call[1]]):
                return pick(ptypes[call[1]]), bits, uses
        return ctype, bits, uses

    # -- control flow -------------------------------------------------------
    def _flow_at(self, info, text, s, r, ctx, src, a):
        """A read used to adjust the context's command offset (+0x10)."""
        stmt_start = max(text.rfind(";", 0, s), text.rfind("{", 0, s), text.rfind("}", 0, s)) + 1
        ends = [x for x in (text.find(";", s), text.find("{", s), text.find("}", s)) if x >= 0]
        stmt_end = min(ends) if ends else len(text)
        stmt = text[stmt_start:stmt_end]
        if not _adjusts_offset(stmt, ctx, text):
            # value assigned to a variable that later adjusts the offset
            m = re.match(r"\s*(?:\w+\s+)?(\w+)\s*=", stmt)
            if not m:
                return
            var = m.group(1)
            for sm in re.finditer(r"[^;{}]*\b%s\b[^;{}]*;" % re.escape(var), text[stmt_end:]):
                if _adjusts_offset(sm.group(0), ctx, text):
                    p = stmt_end + sm.start()
                    cast = re.search(r"\(\s*(%s)\s*\)\s*%s\b" % ("|".join(CTYPES), re.escape(var)), sm.group(0))
                    if cast:
                        r.ctype = cast.group(1)
                    info.flow.append((_depth_kind(text, p), r, src.where(a + p), "commandOffset += operand"))
                    return
            return
        info.flow.append((_depth_kind(text, s), r, src.where(a + s), "commandOffset += operand"))

    def _flow_calls(self, info, text, src, a, ctx, tokreads):
        """Calls passed a command-relative position: an argument (after
        substituting locals by their assigned expressions) that adds a 4-byte
        operand to the current opcode's byteLength, i.e. an offset from the
        next command. With the context's programBase (+0x14) and
        commandOffset (+0x10) added it is a pointer to data in the script
        ("data"); without them it is an offset handed to a thread creator
        ("fork", EventScript_Fork.c:23 adds the parent's offset)."""
        assigns = {}
        for m in re.finditer(r"(?:\b\w+\s+\**)?\b(\w+)\s*=(?!=)\s*([^;]*);", text):
            assigns.setdefault(m.group(1), []).append(m.group(2))

        def expand(e):
            for _ in range(3):
                def sub(m):
                    v = assigns.get(m.group(0))
                    return "(%s)" % v[0] if v and len(v) == 1 else m.group(0)
                e = re.sub(r"\b[A-Za-z_]\w*\b", sub, e)
            return e

        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", text):
            fname = m.group(1)
            if fname in scriptvm.KEYWORDS or fname in CTYPES:
                continue
            close = scriptvm.match_paren(text, m.end() - 1)
            if close < 0:
                continue
            args = scriptvm.split_args(text[m.end():close])
            for j, arg in enumerate(args):
                ex = expand(arg)
                if not ("gEventScriptOpcodeTable" in ex and "byteLength" in ex):
                    continue
                field = None
                for t in TOKEN_RE.findall(ex):
                    r = tokreads.get(int(t))
                    if r is not None and r.size == 4:
                        field = r
                if field is None:
                    continue
                field.ctype = "s32"
                absolute = re.search(r"\[\s*5\s*\]|\+\s*0x14\s*\)|programBase|codeBase", ex) and \
                    re.search(r"\[\s*4\s*\]|\+\s*0x10\s*\)|commandOffset|instructionOffset", ex)
                where = src.where(a + m.start())
                if absolute:
                    info.flow.append(("data", field, where, fname))
                    continue
                note = "thread created by %s at next command + operand" % fname
                if j + 1 < len(args):
                    t = args[j + 1].strip()
                    if re.match(r"^(0x[0-9a-fA-F]+|\d+)$", t):
                        note += "; thread id 0x%x" % int(t, 0)
                    elif TOKEN_RE.match(t):
                        note += "; thread id from [%d]" % tokreads[int(TOKEN_RE.match(t).group(1))].off
                info.flow.append(("fork", field, where, note))
            if re.search(r"MeasureCommandBlock", fname):
                info.flow.append(("measure", None, src.where(a + m.start()), "%s walks the following commands" % fname))
        # programBase (+0x14, include/event_script_context.h:26) replaced through the
        # context parameter or a local copy of it.
        names = set(x[0] for x in self._aliases(text, ctx, 0))
        for nm in names:
            e = re.escape(nm)
            pat = (r"(\b%s\s*->\s*(?:f14|programBase|codeBase)|\b%s\s*\[\s*5\s*\]|"
                   r"\(\s*%s\s*\+\s*0x14\s*\))\s*=(?!=)" % (e, e, e))
            m = re.search(pat, text)
            if m:
                info.flow.append(("program", None, src.where(a + m.start()), "programBase replaced"))
                break


def _sub_keep(pat, rep, text):
    """re.sub; tokens carry their own source position, so the text may
    change length."""
    return re.sub(pat, rep, text)


def _calls_with(text, var):
    """(function, argument index) of every call in TEXT passed VAR as a
    whole argument (possibly cast)."""
    out = []
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", text):
        if m.group(1) in scriptvm.KEYWORDS or m.group(1) in CTYPES:
            continue
        close = scriptvm.match_paren(text, m.end() - 1)
        if close < 0:
            continue
        for j, arg in enumerate(scriptvm.split_args(text[m.end():close])):
            ar = re.sub(r"^\s*\((?:const\s+)?\w+\s*\)\s*", "", arg).strip()
            if ar == var:
                out.append((m.group(1), j))
    return out


def _enclosing_call(text, pos):
    """(function name, argument index) of the innermost call around POS;
    None inside an array index or when a statement boundary comes first."""
    depth = 0
    i = pos - 1
    commas = 0
    while i >= 0:
        c = text[i]
        if c in ")]":
            depth += 1
        elif c == "[":
            if depth == 0:
                return None
            depth -= 1
        elif c == "(":
            if depth == 0:
                m = re.search(r"\b([A-Za-z_]\w*)\s*$", text[:i])
                if m and m.group(1) in scriptvm.KEYWORDS:
                    return None
                if m and m.group(1) not in CTYPES:
                    return (m.group(1), commas)
                commas = 0   # a cast or grouping paren: keep looking outward
            else:
                depth -= 1
        elif c == "," and depth == 0:
            commas += 1
        elif c in ";{}":
            return None
        i -= 1
    return None


def _adjusts_offset(stmt, ctx, body):
    """STMT adds to the context word at +0x10 (commandOffset,
    include/event_script_context.h:25)."""
    return bool(re.search(r"(\+\s*0x10\s*\)\s*\+=|\[\s*4\s*\]\s*\+=|->\s*(?:f10|commandOffset|instructionOffset)\s*\+=)", stmt))


def _depth_kind(text, pos):
    """'jump' when POS is at the top level of the function body, else
    'branch' (inside an if/switch block)."""
    depth = 0
    for c in text[:pos]:
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
    return "jump" if depth <= 1 else "branch"


class OpcodeSet(object):
    """The parsed table plus the per-handler analysis."""

    def __init__(self, ops, analyzer, end_statuses):
        self.ops = ops
        self.analyzer = analyzer
        self.end_statuses = set(end_statuses)
        for o in ops:
            o.info = analyzer.handler(o.handler)

    def __len__(self):
        return len(self.ops)

    def get(self, op):
        return self.ops[op] if 0 <= op < len(self.ops) else None

    def is_terminator(self, op):
        """Every constant return ends the task (and none computed)."""
        o = self.get(op)
        if o is None:
            return False
        i = o.info
        return bool(i.returns) and not i.computed_return and i.returns <= self.end_statuses

    def flow(self, op):
        o = self.get(op)
        return o.info.flow if o else []

    def is_jump(self, op):
        return any(k == "jump" for k, _, _, _ in self.flow(op))


def end_statuses(sources):
    """Statuses after which EventScript_UpdateTask destroys the task: the
    constants compared with the result of EventScript_RunUntilYield."""
    return end_statuses_from(sources, "EventScript_UpdateTask")


def end_statuses_from(sources, name):
    src = sources.source_of(name)
    if src is not None:
        fn = src.function(name)
        if fn:
            _, a, b, _ = fn
            body = src.text[a:b]
            m = re.search(r"(\w+)\s*=\s*EventScript_RunUntilYield\s*\([^;]*;\s*if\s*\(([^)]*)\)", body)
            if m:
                vals = [int(x, 0) for x in re.findall(r"%s\s*==\s*(0x[0-9a-fA-F]+|\d+)" % re.escape(m.group(1)), m.group(2))]
                if vals:
                    return vals, src.where(a + m.start(2))
    return [0x2d, 0x2f], "fallback (%s not found)" % name


_OPSET = None


def opcode_set():
    global _OPSET
    if _OPSET is None:
        sources = SourceSet()
        ops = parse_table(open(TABLE_SRC, encoding="latin-1").read())
        ends, _ = end_statuses(sources)
        _OPSET = OpcodeSet(ops, Analyzer(sources), ends)
    return _OPSET


# ---------------------------------------------------------------------------
# Instruction sweep
# ---------------------------------------------------------------------------
class Insn(object):
    __slots__ = ("off", "op", "length", "fields", "targets", "kinds", "raw")

    def __init__(self, off, op, length):
        self.off, self.op, self.length = off, op, length
        self.fields = []     # (Read, value)
        self.targets = []    # (kind, target offset, consumer)
        self.kinds = set()
        self.raw = []        # (offset, byte) of unproven operand bytes


def decode(opset, data, off):
    """Decode the instruction at OFF (no bounds checks beyond the data)."""
    op = u16(data, off)
    o = opset.get(op)
    ins = Insn(off, op, o.length)
    info = o.info
    read = info.read_bytes()
    for r in info.fields():
        if r.off + r.size > o.length:
            continue
        raw = int.from_bytes(data[off + r.off:off + r.off + r.size], "little")
        ins.fields.append((r, sval(raw, r.ctype)))
    for n in range(2, o.length):
        if n not in read:
            ins.raw.append((n, data[off + n]))
    for kind, r, _, note in info.flow:
        ins.kinds.add(kind)
        if kind in ("jump", "branch", "fork", "data") and r is not None and r.off + r.size <= o.length:
            raw = int.from_bytes(data[off + r.off:off + r.off + r.size], "little")
            delta = sval(raw, r.ctype)
            # EventScriptDispatch.c:10-11: the handler adjusts commandOffset,
            # then the loop adds byteLength; a fork starts at the parent's
            # offset + byteLength + operand (EventScript_Fork.c:23); a data
            # pointer is programBase + commandOffset + byteLength + operand.
            ins.targets.append((kind, off + o.length + delta, note if kind == "data" else None))
    return ins


class DataParser(object):
    """A record list read through a command's data pointer, with the
    constants of its consumer's C: records of STEP_SET bytes when
    (first & MASK) != 0, else STEP_CLEAR bytes; stops at a first byte equal
    to TERM (checked before each record and after it) or after LIMIT
    records. Built from the C of the consumer by parse_data_consumer."""

    def __init__(self, consumer, term, mask, step_set, step_clear, limit, where):
        self.consumer, self.term, self.mask = consumer, term, mask
        self.step_set, self.step_clear, self.limit, self.where = step_set, step_clear, limit, where

    def length(self, data, off, end):
        """Bytes read from OFF, or None if the list runs past END."""
        p, i = off, 0
        while i < self.limit:
            if p >= end:
                return None
            if data[p] == self.term:
                return p + 1 - off
            p += self.step_set if data[p] & self.mask else self.step_clear
            if p > end:
                return None
            if p < end and data[p] == self.term:
                return p + 1 - off
            i += 1
        return p - off


def parse_data_consumer(sources, name):
    """DataParser for consumer NAME from its C (the EventPath_LoadDefinitions
    shape), or None when the body does not have that shape."""
    src = sources.source_of(name)
    fn = src.function(name) if src else None
    if not fn:
        return None
    params, a, b, start = fn
    if not params:
        return None
    body = src.text[a:b]
    p = re.escape(params[0])
    n = r"(0x[0-9a-fA-F]+|\d+)"
    term = re.search(r"\b%s\s*\[\s*0\s*\]\s*==\s*%s" % (p, n), body)
    mask = re.search(r"\(\s*%s\s*\[\s*0\s*\]\s*&\s*%s\s*\)\s*!=\s*0" % (p, n), body)
    steps = re.findall(r"\b%s\s*\+=\s*%s" % (p, n), body)
    limit = re.search(r"\b\w+\s*<\s*%s\s*\)" % n, body)
    if not (term and mask and len(steps) == 2 and limit):
        return None
    return DataParser(name, int(term.group(1), 0), int(mask.group(1), 0), int(steps[0], 0),
                      int(steps[1], 0), int(limit.group(1), 0), src.where(start))


class Region(object):
    """One code section of an event file: an offset table (u32 offsets from
    the section start; EventScript_Start.c:15-16,
    EventScript_RunIndexedProgramUntilYield.c:7-8) followed by commands and
    the data blocks commands point at."""

    def __init__(self, name, start, end):
        self.name, self.start, self.end = name, start, end
        self.entries = []
        self.table_end = start
        self.insns = []
        self.by_off = {}
        self.blocks = {}         # data start -> (end, consumer)
        self.cover = Counter()
        self.errors = []
        self.pad_values = Counter()
        self.unterminated = []   # segment starts whose last command is not a terminator
        self.orphans = []        # swept starts that are neither entries nor targets
        self.unref = []          # (start, end) of unreferenced data lists


def table_entries(data, start, end):
    """Leading u32 offsets that point inside the section past the table so
    far. The count is not stored anywhere the C reads (EventScript_Start.c:16
    and EventScript_RunIndexedProgramUntilYield.c:8 index it directly);
    this inference is unproven and checked by every entry landing on a
    command."""
    n = end - start
    out = []
    lo = n
    while 4 * (len(out) + 1) <= min(lo, n):
        v = u32(data, start + 4 * len(out))
        if v < 4 * (len(out) + 1) or v >= n:
            break
        out.append(v)
        lo = min(lo, v)
    while out and 4 * len(out) > min(out):
        out.pop()
    return out


def _sweep_segment(opset, data, reg, pc, end, mark, final):
    last = None
    while pc < end:
        o = opset.get(u16(data, pc)) if pc + 2 <= end else None
        fits = o is not None and pc + o.length <= end
        if not fits and last is not None and (opset.is_terminator(last.op) or opset.is_jump(last.op)) \
                and end - pc < 4 and end % 4 == 0:
            # Observed alignment fill after a terminator; no C reads it.
            for q in range(pc, end):
                mark[q - reg.start] = 3
                reg.pad_values[data[q]] += 1
            reg.cover["padding"] += end - pc
            return last, end
        if not fits:
            if final:
                if pc + 2 > end:
                    reg.errors.append("%s: truncated opcode at 0x%x" % (reg.name, pc))
                elif o is None:
                    reg.errors.append("%s: unknown opcode 0x%x at 0x%x" % (reg.name, u16(data, pc), pc))
                else:
                    reg.errors.append("%s: %s at 0x%x crosses 0x%x" % (reg.name, o.name, pc, end))
            return last, pc
        ins = decode(opset, data, pc)
        reg.insns.append(ins)
        reg.by_off[pc] = ins
        for q in range(pc, pc + o.length):
            mark[q - reg.start] = 2
        reg.cover["code"] += o.length
        last = ins
        pc += o.length
    return last, pc


def _unreferenced_lists(data, s, e, parsers, reg, mark):
    """True (and marked) when [S, E), a gap no entry starts, decodes exactly
    as records of a known data consumer: lists ending at its terminator,
    or records running into a referenced list that starts at E. No command
    points at the gap, so this is identified by shape only (unproven)."""
    for p in parsers.values():
        pc, last_term = s, False
        while pc < e:
            if data[pc] == p.term:
                pc += 1
                last_term = True
                continue
            pc += p.step_set if data[pc] & p.mask else p.step_clear
            last_term = False
        if pc == e and (last_term or e in reg.blocks):
            for q in range(s, e):
                mark[q - reg.start] = 5
            reg.cover["data_unreferenced"] += e - s
            reg.unref.append((s, e))
            return True
    return False


def sweep_region(opset, data, reg, parsers=None):
    """Linear sweep from every table entry and every data block end to the
    next entry, block or section end (EventScript_MeasureCommandBlock,
    EventScriptDispatch.c:16-25, walks commands the same way), repeated
    until the data blocks the commands point at stop changing."""
    parsers = parsers if parsers is not None else {}
    n = reg.end - reg.start
    if n <= 0:
        return reg
    reg.entries = table_entries(data, reg.start, reg.end)
    if not reg.entries:
        reg.errors.append("%s: no table entry points into the section" % reg.name)
        reg.cover["unaccounted"] += n
        return reg
    reg.table_end = reg.start + 4 * len(reg.entries)
    entry_abs = sorted(set(reg.start + e for e in reg.entries))
    for it in range(16):
        final = it == 15
        mark = bytearray(n)
        for q in range(4 * len(reg.entries)):
            mark[q] = 1
        reg.insns, reg.by_off, reg.cover = [], {}, Counter()
        reg.pad_values, reg.unterminated, reg.orphans, reg.errors = Counter(), [], [], []
        reg.unref = []
        reg.cover["table"] = 4 * len(reg.entries)
        bad_block = []
        for s, (e, c) in sorted(reg.blocks.items()):
            if any(mark[q - reg.start] for q in range(s, e)):
                bad_block.append("%s: %s data at 0x%x-0x%x overlaps the table or another block" % (reg.name, c, s, e))
            for q in range(s, e):
                mark[q - reg.start] = 4
            reg.cover["data"] += e - s
        bounds = sorted(set(entry_abs) | set(reg.blocks) | set(e for e, _ in reg.blocks.values()) | {reg.end})
        starts = sorted(set(entry_abs) | set(e for e, _ in reg.blocks.values() if e < reg.end) | {reg.table_end})
        done_pass = []
        for s in starts:
            if s >= reg.end or mark[s - reg.start]:
                continue
            e = min(b for b in bounds if b > s)
            if s not in entry_abs and _unreferenced_lists(data, s, e, parsers, reg, mark):
                continue
            last, pc = _sweep_segment(opset, data, reg, s, e, mark, True)
            done_pass.append((s, last, pc, e))
        # Data blocks named by this pass.
        new = False
        for ins in reg.insns:
            for kind, t, consumer in ins.targets:
                if kind != "data" or t in reg.blocks:
                    continue
                p = parsers.get(consumer)
                if p is None or not (reg.start <= t < reg.end):
                    continue
                ln = p.length(data, t, reg.end)
                if ln is None:
                    continue
                reg.blocks[t] = (t + ln, consumer)
                new = True
        if new and not final:
            continue
        reg.errors.extend(bad_block)
        targets = set(t for ins in reg.insns for k, t, _ in ins.targets if k != "data")
        for s, last, pc, e in done_pass:
            if pc == e and (last is None or not (opset.is_terminator(last.op) or opset.is_jump(last.op))):
                reg.unterminated.append(s)
            if s not in entry_abs and s not in targets:
                reg.orphans.append(s)
        for ins in reg.insns:
            for kind, t, consumer in ins.targets:
                if kind == "data" and t not in reg.blocks:
                    reg.errors.append("%s: %s at 0x%x points at 0x%x, no data parser for %s or outside the section"
                                      % (reg.name, opset.get(ins.op).name, ins.off, t, consumer))
        reg.cover["unaccounted"] = sum(1 for x in mark if x == 0)
        break
    return reg


class EventFile(object):
    """One ev_all entry as EventScript_LoadResources and
    EventScript_PrepareLoadedResources read it."""

    def __init__(self, data, opset, name="?", parsers=None):
        self.data, self.opset, self.name = data, opset, name
        self.parsers = parsers if parsers is not None else data_parsers(opset)
        self.kind = None
        self.header = None
        self.regions = []
        self.cover = Counter()
        self.errors = []

    def parse(self):
        d = self.data
        if len(d) == 0:
            self.kind = "empty"
            return self
        if len(d) == ABSENT_SIZE:
            # EventScriptArchiveResources.c:164-167: a 4-byte entry is no event.
            self.kind = "absent"
            self.cover["absent_marker"] = 4
            return self
        if len(d) < HEADER_SIZE:
            self.kind = "bad"
            self.errors.append("shorter than the header")
            self.cover["unaccounted"] = len(d)
            return self
        self.kind = "script"
        h = struct.unpack_from("<4I", d, 0)
        self.header = h
        self.cover["header"] = HEADER_SIZE
        if not (HEADER_SIZE <= h[0] <= h[1] <= h[2] <= h[3] <= len(d)):
            self.errors.append("header offsets out of order: %s" % ", ".join("0x%x" % x for x in h))
            self.cover["unaccounted"] = len(d) - HEADER_SIZE
            return self
        if h[0] > HEADER_SIZE:
            # Bytes between the header and base[0]: no C reads them. Counted
            # as an unread header copy only when they repeat the header.
            gap = d[HEADER_SIZE:h[0]]
            if len(gap) % HEADER_SIZE == 0 and gap == d[:HEADER_SIZE] * (len(gap) // HEADER_SIZE):
                self.cover["unread_header_copy"] = len(gap)
            else:
                self.cover["unaccounted"] += len(gap)
                self.errors.append("%d unread bytes between the header and base[0]" % len(gap))
        # base[0] message data (EventScriptArchiveResources.c:106, replaced at :44-46
        # by the ev_msg entry when that has bytes), base[1] secondary section
        # (:32, -1 when equal to base[2], :51), base[2] indexed programs (:34,
        # GetIndexedProgramData), base[3] script offsets (:35, GetScriptOffsets).
        self.cover["message_data"] = h[1] - h[0]
        self.cover["secondary"] = h[2] - h[1]
        for name, a, b in (("indexed", h[2], h[3]), ("scripts", h[3], len(d))):
            r = sweep_region(self.opset, d, Region(name, a, b), self.parsers)
            self.regions.append(r)
            for k, v in r.cover.items():
                self.cover[(name + "_" + k) if k != "unaccounted" else k] += v
            self.errors.extend(r.errors)
        return self

    def region(self, name):
        for r in self.regions:
            if r.name == name:
                return r
        return None

    def check_targets(self):
        bad, n = [], 0
        for r in self.regions:
            for ins in r.insns:
                for kind, t, _ in ins.targets:
                    if kind == "data":
                        continue
                    n += 1
                    if t not in r.by_off:
                        bad.append("%s %s at 0x%x targets 0x%x, not a command of the section"
                                   % (r.name, kind, ins.off, t))
            for i, e in enumerate(r.entries):
                if r.start + e not in r.by_off:
                    bad.append("%s entry %d (0x%x) not on a command" % (r.name, i, r.start + e))
        return n, bad


_PARSERS = {}


def data_parsers(opset):
    """Consumer name -> DataParser for every data-pointer opcode."""
    key = id(opset)
    if key not in _PARSERS:
        out = {}
        for o in opset.ops:
            for kind, r, where, consumer in o.info.flow:
                if kind == "data" and consumer not in out:
                    out[consumer] = parse_data_consumer(opset.analyzer.sources, consumer)
        _PARSERS[key] = dict((k, v) for k, v in out.items() if v is not None)
    return _PARSERS[key]


# ---------------------------------------------------------------------------
# Files
# ---------------------------------------------------------------------------
def load_ffta2fs():
    """The file layer: tools/ffta2fs.py (same seam as scriptvm.load_ffta2fs)."""
    return scriptvm.load_ffta2fs()


def path_of(key):
    sym, lit = PATH_SYMS[key]
    try:
        s = scriptvm.read_cstr(sym)
    except (OSError, KeyError):
        s = None
    return s or lit


class Archive(object):
    def __init__(self, rom=None):
        mod = load_ffta2fs()
        self.mod = mod
        self.fs = mod.open_rom(rom or os.environ.get("FFTA2_ROM") or os.path.join(ROOT, "baserom.nds"))
        self.ev = self.fs.pak(path_of("ev_idx"), path_of("ev_pak"))
        self.bt = self.fs.pak(path_of("bt_idx"), path_of("bt_pak"))

    @staticmethod
    def read(pak, n, mod):
        """(bytes, None) or (None, reason) for entry N."""
        try:
            d = pak.read(n)
        except mod.FormatError as e:
            return None, str(e)
        if d is None:
            return None, "no data"
        return d, None


_ARCHIVE = None


def archive():
    global _ARCHIVE
    if _ARCHIVE is None:
        _ARCHIVE = Archive()
    return _ARCHIVE


def event_files():
    ar = archive()
    for n in range(ar.ev.count()):
        e = ar.ev.entry(n)
        d, why = Archive.read(ar.ev, n, ar.mod)
        yield n, e, d, why


def btscr_files():
    ar = archive()
    for n in range(ar.bt.count()):
        e = ar.bt.entry(n)
        d, why = Archive.read(ar.bt, n, ar.mod)
        yield n, e, d, why


# ---------------------------------------------------------------------------
# Listing
# ---------------------------------------------------------------------------
def labels_of(ef):
    lab = {}
    for r in ef.regions:
        pre = "prog" if r.name == "indexed" else "script"
        for i, e in enumerate(r.entries):
            lab.setdefault(r.start + e, "%s_%d" % (pre, i))
        for ins in r.insns:
            for kind, t, _ in ins.targets:
                lab.setdefault(t, {"fork": "T_%04x", "data": "D_%04x"}.get(kind, "L_%04x") % t)
    return lab


def format_insn(opset, ins, lab):
    o = opset.get(ins.op)
    parts = []
    flow_fields = {}
    for kind, r, _, _ in o.info.flow:
        if r is not None:
            flow_fields[r.key()] = kind
    tlist = list(ins.targets)
    for r, v in ins.fields:
        if r.key() in flow_fields and tlist:
            kind, t, _ = tlist.pop(0)
            parts.append("%s=%s" % ({"fork": "thread", "data": "data"}.get(kind, "to"), lab.get(t, "0x%x" % t)))
            continue
        if r.ctype in ("s8", "s16", "s32", "int"):
            parts.append("[%d]=%d" % (r.off, v))
        else:
            parts.append("[%d]=0x%x" % (r.off, v))
    for n, b in ins.raw:
        parts.append("?%d=0x%02x" % (n, b))
    return "%-34s %s" % (o.name, " ".join(parts))


def listing(ef):
    opset = ef.opset
    lab = labels_of(ef)
    out = ["; %s  size=0x%x kind=%s" % (ef.name, len(ef.data), ef.kind)]
    if ef.header:
        out.append("; header: message=0x%x secondary=0x%x indexed=0x%x scripts=0x%x" % ef.header)
    out.append("; coverage: " + ", ".join("%s=%d" % kv for kv in sorted(ef.cover.items())))
    for e in ef.errors:
        out.append("; ERROR %s" % e)
    for r in ef.regions:
        out.append("")
        out.append("; section %s 0x%x-0x%x, %d entries (count inferred), %d data blocks"
                   % (r.name, r.start, r.end, len(r.entries), len(r.blocks)))
        for i, e in enumerate(r.entries):
            out.append(";   [%d] +0x%x -> 0x%04x" % (i, e, r.start + e))
        items = [(ins.off, 0, ins) for ins in r.insns] + [(s, 1, (e, c)) for s, (e, c) in r.blocks.items()]
        items += [(s, 1, (e, "unreferenced list")) for s, e in r.unref]
        for off, k, it in sorted(items, key=lambda x: (x[0], x[1])):
            if off in lab:
                out.append("%s:" % lab[off])
            if k == 1:
                e, c = it
                out.append("  %04x  .data %s (%d bytes) %s" % (off, c, e - off, ef.data[off:e].hex()))
                continue
            mark = "   ; end" if opset.is_terminator(it.op) else ""
            out.append("  %04x  %s%s" % (off, format_insn(opset, it, lab), mark))
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------
# Opcode table output
# ---------------------------------------------------------------------------
def operand_text(o):
    info = o.info
    fl = info.fields()
    flow_fields = dict((r.key(), k) for k, r, _, _ in info.flow if r is not None)
    parts = []
    for r in fl:
        t = r.text()
        if r.key() in flow_fields:
            t += " " + flow_fields[r.key()]
        parts.append(t)
    read = info.read_bytes()
    unp = [n for n in range(2, o.length) if n not in read]
    if unp:
        parts.append("unproven %s" % ",".join(str(n) for n in unp))
    beyond = sorted(n for n in read if n >= o.length)
    if beyond:
        parts.append("reads beyond length: %s" % ",".join(str(n) for n in beyond))
    via = []
    for r in info.reads:
        if r.via and not r.opcode and r.via not in via:
            via.append(r.via)
    if via:
        parts.append("via %s" % ", ".join(via))
    return "; ".join(parts) if parts else "-"


def status_text(opset, o):
    i = o.info
    s = sorted(i.returns)
    t = ",".join("0x%x" % x for x in s)
    if i.computed_return:
        t += (",+computed" if t else "computed")
    return t or "-"


def flow_text(o):
    out = []
    for kind, r, where, note in o.info.flow:
        if kind == "pointer":
            continue
        out.append("%s (%s)" % (kind, where))
    return "; ".join(out)


def cmd_opcodes(args):
    opset = opcode_set()
    md = "--markdown" in args
    if md:
        print("| op | len | handler | operands | status | control flow | source |")
        print("|---|---|---|---|---|---|---|")
    for o in opset.ops:
        info = o.info
        where = info.where or "(no C body)"
        if md:
            print("| 0x%02x | %d | %s | %s | %s | %s | %s; table %s |" % (
                o.op, o.length, o.handler, operand_text(o).replace("|", "/"),
                status_text(opset, o), flow_text(o) or "-", where, o.where.split(":")[-1]))
        else:
            print("0x%02x len=%d %-55s %s" % (o.op, o.length, o.handler, where))
            print("      operands: %s" % operand_text(o))
            print("      status:   %s%s" % (status_text(opset, o), "  (terminator)" if opset.is_terminator(o.op) else ""))
            ft = flow_text(o)
            if ft:
                print("      flow:     %s" % ft)
            for n in info.notes:
                print("      note:     %s" % n)
    return 0


# ---------------------------------------------------------------------------
# Commands
# ---------------------------------------------------------------------------
def cmd_list(args):
    opset = opcode_set()
    print("ev_all: %s + %s" % (path_of("ev_idx"), path_of("ev_pak")))
    for n, e, d, why in event_files():
        if d is None:
            print("%4d  type=%d  -           unreadable (%s)" % (n, e.type, why))
            continue
        ef = EventFile(d, opset, "ev_all:%d" % n).parse()
        if ef.kind != "script":
            print("%4d  type=%d  0x%05x  %s" % (n, e.type, len(d), ef.kind))
            continue
        ix, sc = ef.region("indexed"), ef.region("scripts")
        print("%4d  type=%d  0x%05x  script  indexed=%d scripts=%d code=%d%s" % (
            n, e.type, len(d), len(ix.entries) if ix else 0, len(sc.entries) if sc else 0,
            ef.cover["indexed_code"] + ef.cover["scripts_code"], "  ERRORS" if ef.errors else ""))
    print("btscr_all: %s + %s" % (path_of("bt_idx"), path_of("bt_pak")))
    for n, e, d, why in btscr_files():
        if d is None:
            print("%4d  type=%d  -        unreadable (%s)" % (n, e.type, why))
        elif not d:
            print("%4d  type=%d  0x%05x  empty" % (n, e.type, 0))
        else:
            print("%4d  type=%d  0x%05x  scriptvm" % (n, e.type, len(d)))
    return 0


def btscr_program(n, d):
    prog = scriptvm.Program(d, "btscr_all:%d" % n).sweep()
    return prog


def cmd_dis(args):
    out = None
    if "-o" in args:
        i = args.index("-o")
        out = args[i + 1]
        args = args[:i] + args[i + 2:]
    if not args:
        print("usage: eventscript.py dis N|btscr:N [-o FILE]")
        return 2
    spec = args[0]
    ar = archive()
    if spec.startswith("btscr:"):
        n = int(spec.split(":", 1)[1], 0)
        d, why = Archive.read(ar.bt, n, ar.mod)
        if not d:
            print("btscr_all entry %d: %s" % (n, why or "empty"))
            return 1
        text = scriptvm.listing(btscr_program(n, d), "event")
    else:
        n = int(spec, 0)
        d, why = Archive.read(ar.ev, n, ar.mod)
        if d is None:
            print("ev_all entry %d: %s" % (n, why))
            return 1
        text = listing(EventFile(d, opcode_set(), "ev_all:%d" % n).parse())
    if out:
        with open(out, "w") as f:
            f.write(text)
    else:
        sys.stdout.write(text)
    return 0


def cmd_dump(args):
    opset = opcode_set()
    if not os.path.isdir(OUTDIR):
        os.makedirs(OUTDIR)
    k = 0
    for n, e, d, why in event_files():
        if not d or len(d) <= ABSENT_SIZE:
            continue
        ef = EventFile(d, opset, "ev_all:%d" % n).parse()
        with open(os.path.join(OUTDIR, "ev_all_%04d.txt" % n), "w") as f:
            f.write(listing(ef))
        k += 1
    for n, e, d, why in btscr_files():
        if not d:
            continue
        with open(os.path.join(OUTDIR, "btscr_all_%04d.txt" % n), "w") as f:
            f.write(scriptvm.listing(btscr_program(n, d), "event"))
        k += 1
    print("wrote %d listings to %s" % (k, os.path.relpath(OUTDIR, ROOT)))
    return 0


def cmd_check(args):
    opset = opcode_set()
    fail = 0
    # --- the table and the handlers
    missing = [o for o in opset.ops if o.info.missing]
    beyond = [o for o in opset.ops if any(n >= o.length for n in o.info.read_bytes())]
    unproven = sum(1 for o in opset.ops for n in range(2, o.length) if n not in o.info.read_bytes())
    kinds = Counter(k for o in opset.ops for k, _, _, _ in o.info.flow if k != "pointer")
    term = [o.name for o in opset.ops if opset.is_terminator(o.op)]
    print("opcodes: %d (%s), handlers without C body: %d, reads beyond byteLength: %d, unproven operand bytes: %d"
          % (len(opset), os.path.relpath(TABLE_SRC, ROOT), len(missing), len(beyond), unproven))
    print("control flow: %s; terminators: %s; end statuses %s"
          % (", ".join("%s=%d" % kv for kv in sorted(kinds.items())), ", ".join(term),
             ",".join("0x%x" % s for s in sorted(opset.end_statuses))))
    for o in missing:
        print("  FAIL no C body for %s (opcode 0x%x)" % (o.handler, o.op))
    for o in beyond:
        print("  note %s reads bytes beyond its byteLength (%s)" % (o.handler, operand_text(o)))
    if missing or not term:
        fail = 1
    # --- ev_all
    files_by_kind = Counter()
    cover = Counter()
    nfail = 0
    ntargets = 0
    pad_values = Counter()
    unterminated = 0
    enq, vmids = Counter(), Counter()
    enq_bad = 0
    enq_out = Counter()
    total = 0
    unknown = ncmds = ndata = nblocks = nunref = norphan = 0
    for n, e, d, why in event_files():
        total += 1
        if d is None:
            files_by_kind["unreadable(type %d)" % e.type] += 1
            continue
        ef = EventFile(d, opset, "ev_all:%d" % n).parse()
        files_by_kind[ef.kind] += 1
        if ef.kind != "script":
            for k, v in ef.cover.items():
                cover[k] += v
            continue
        nt, bad = ef.check_targets()
        ntargets += nt
        errs = ef.errors + bad
        if sum(ef.cover.values()) != len(d):
            errs.append("coverage %d != size %d" % (sum(ef.cover.values()), len(d)))
        for k, v in ef.cover.items():
            cover[k] += v
        nscripts = len(ef.region("scripts").entries) if ef.region("scripts") else 0
        unknown += sum(1 for x in errs if "unknown opcode" in x)
        for r in ef.regions:
            ncmds += len(r.insns)
            ndata += sum(1 for ins in r.insns for k, _, _ in ins.targets if k == "data")
            nblocks += len(r.blocks)
            nunref += len(r.unref)
            norphan += len(r.orphans)
            pad_values.update(r.pad_values)
            unterminated += len(r.unterminated)
            for ins in r.insns:
                for fr, v in ins.fields:
                    for callee, j in fr.uses:
                        if callee == "EventScript_Enqueue":
                            enq[v] += 1
                            if not (0 <= v < nscripts):
                                enq_bad += 1
                                enq_out[(r.name, v, nscripts)] += 1
                        if callee == "ScriptVm_CallFunction" and j == 1:
                            vmids[v] += 1
        if errs:
            nfail += 1
            if nfail <= 20:
                for x in errs[:5]:
                    print("  FAIL ev_all:%d %s" % (n, x))
    print("ev_all entries: %d (%s)" % (total, ", ".join("%s=%d" % kv for kv in sorted(files_by_kind.items()))))
    print("ev_all bytes: %d (%s)" % (sum(cover.values()), ", ".join("%s=%d" % kv for kv in sorted(cover.items()))))
    print("ev_all commands: %d; unknown opcodes: %d; branch/jump/fork targets: %d (all on a command unless listed above)"
          % (ncmds, unknown, ntargets))
    print("ev_all data pointers: %d into %d data lists; unreferenced lists: %d; swept starts that are neither "
          "entries nor targets: %d" % (ndata, nblocks, nunref, norphan))
    print("ev_all script files failing: %d; segments not ending at a terminator: %d" % (nfail, unterminated))
    print("padding byte values: %s" % (", ".join("0x%02x=%d" % kv for kv in sorted(pad_values.items())) or "-"))
    print("EnqueueScript ids: %d uses, %d name an id at or past the enqueuing file's script-table count "
          "(reported, not failed; what runs then is untraced)" % (sum(enq.values()), enq_bad))
    if enq_out:
        bysec = Counter()
        for (sec, v, ns), k in enq_out.items():
            bysec[(sec, v - ns)] += k
        print("  by section and (id - script count): %s" % ", ".join(
            "%s%+d=%d" % (sec, dv, k) for (sec, dv), k in sorted(bysec.items())))
    if nfail or cover.get("unaccounted") or unterminated or norphan or unknown:
        fail = 1
    # --- the paks tile: every byte of ev_all.pak/btscr_all.pak is in exactly
    # one entry, and the type-7 entries store no bytes.
    for label, pk in (("ev_all", archive().ev), ("btscr_all", archive().bt)):
        try:
            probs = pk.index.problems(pk.ref.size)
            stored = sum(pk.entry(i).stored for i in range(pk.count()))
            t7 = [i for i in range(pk.count()) if pk.entry(i).type == 7 and pk.entry(i).stored != 0]
        except AttributeError as ex:
            print("  FAIL %s: cannot check the pak tiling (%s)" % (label, ex))
            fail = 1
            continue
        print("%s.pak: %d bytes, entries store %d, layout problems: %d, type-7 entries with bytes: %d"
              % (label, pk.ref.size, stored, len(probs), len(t7)))
        if probs or t7 or stored != pk.ref.size:
            fail = 1
    # --- btscr_all (ScriptVm programs bound by EventScriptArchiveResources.c:127-134)
    bkinds = Counter()
    bcover = Counter()
    bfail = 0
    fids = set()
    ch = scriptvm.chain("event")
    unresolved = 0
    for n, e, d, why in btscr_files():
        if d is None:
            bkinds["unreadable(type %d)" % e.type] += 1
            continue
        if not d:
            bkinds["empty"] += 1
            continue
        bkinds["scriptvm"] += 1
        prog = btscr_program(n, d)
        errs = prog.errors + prog.check_header() + prog.check_targets() + prog.check_tree()
        if sum(prog.cover.values()) != len(d) or prog.cover.get("unswept"):
            errs.append("coverage %d != size %d" % (sum(prog.cover.values()), len(d)))
        for ins in prog.insns:
            if ins.op == 49 and ins.native not in ch.natives:
                unresolved += 1
        bcover.update(prog.cover)
        fids.update(f[0] for f in prog.funcs)
        if errs:
            bfail += 1
            for x in errs[:3]:
                print("  FAIL btscr_all:%d %s" % (n, x))
    print("btscr_all entries: %d (%s)" % (sum(bkinds.values()), ", ".join("%s=%d" % kv for kv in sorted(bkinds.items()))))
    print("btscr_all bytes: %d (%s); failing programs: %d; unresolved native ids: %d"
          % (sum(bcover.values()), ", ".join("%s=%d" % kv for kv in sorted(bcover.items())), bfail, unresolved))
    known = sum(v for k, v in vmids.items() if k in fids)
    print("CallVmFunction ids: %d uses of %d ids; %d uses name a function id present in some btscr program "
          "(the ev_all -> btscr pairing is data-driven, not checked)" % (sum(vmids.values()), len(vmids), known))
    if bfail or unresolved:
        fail = 1
    print("check: %s" % ("FAIL" if fail else "ok"))
    return fail


def main(argv):
    cmds = {"opcodes": cmd_opcodes, "list": cmd_list, "dis": cmd_dis, "dump": cmd_dump, "check": cmd_check}
    if not argv or argv[0] not in cmds:
        print(__doc__)
        return 2
    return cmds[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
