#!/usr/bin/env python3
"""Control flow and variable webs of one C function, for search.py's roles
mode.

    cflow.py FUNC [SRC]      the function's webs, which may move, and how
                             many pairs interfere

A web is one variable's definitions together with every use they reach.
Two webs interfere when one is live where the other is defined. Giving
webs other variables of the same type, so that no two interfering webs
share one, keeps the program's meaning. That is what banjo's batch 1009
annealer did by hand for func_02087060 (one counter for every outer loop,
per-expansion channel temps; 85 -> 0).

The parser covers the C the drafts use: declarations at the top of
blocks, expression statements, if/else, while, do/while, for, switch with
case/default, labels, goto, break, continue and return; anything else
raises Unsupported. The analysis is conservative: every use in a
statement counts as live on entry to it, a definition kills only in a
statement without `?`, `&&` or `||`, and outside a plain `v = E;` a
definition also interferes with what is live into the statement.
Top-level declarations must be one name each (search.split_decls).
"""
from __future__ import annotations

import re
import sys
from pathlib import Path


class Unsupported(Exception):
    pass


PUNCT = [">>=", "<<=", "...", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&", "||",
         "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^="]
ASSIGN_OPS = {"+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
TYPE_WORDS = {"u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64", "fx32", "BOOL",
              "int", "char", "short", "long", "unsigned", "signed", "void", "float", "double",
              "const", "volatile", "struct", "union", "enum", "register", "static"}
STMT_WORDS = {"if", "else", "while", "do", "for", "switch", "case", "default", "break", "continue",
              "return", "goto", "sizeof"}
TOKEN_RE = re.compile(r"\s+|[A-Za-z_]\w*|0[xX][0-9a-fA-F]+[uUlL]*|\d+(?:\.\d*)?(?:[eE][-+]?\d+)?[uUlLfF]*"
                      r"|'(?:\\.|[^'\\])*'|\"(?:\\.|[^\"\\])*\"|" +
                      "|".join(re.escape(p) for p in PUNCT) + r"|.", re.S)


def blank_comments(text: str) -> str:
    """Comments as spaces, keeping every offset."""
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)


class Tok:
    __slots__ = ("text", "start", "end", "kind")

    def __init__(self, text, start, end, kind):
        self.text, self.start, self.end, self.kind = text, start, end, kind

    def __repr__(self):
        return f"Tok({self.text!r}@{self.start})"


def tokenize(text: str, start: int, end: int) -> list:
    out = []
    pos = start
    while pos < end:
        m = TOKEN_RE.match(text, pos)
        s = m.group(0)
        if not s.isspace():
            if s == "#":
                raise Unsupported("preprocessor line inside the function")
            kind = "id" if (s[0].isalpha() or s[0] == "_") else "num" if s[0].isdigit() else "p"
            out.append(Tok(s, pos, m.end(), kind))
        pos = m.end()
    return out


class Var:
    def __init__(self, vid, name, type_, array, param, scope, decl, init):
        self.id, self.name, self.type, self.array, self.param = vid, name, type_, array, param
        self.scope = scope      # token range in which the name refers to this variable
        self.decl = decl        # index into Model.decls; None for a param
        self.init = init        # declared with an initializer
        self.escaped = False

    def __repr__(self):
        return f"Var({self.name}:{self.type})"


class Occ:
    """One appearance of a variable: kind 'use', 'def' or 'usedef'; tok -1
    for the definition every variable gets at function entry."""
    __slots__ = ("tok", "var", "kind", "node", "id")

    def __init__(self, tok, var, kind):
        self.tok, self.var, self.kind, self.node, self.id = tok, var, kind, None, None


class Node:
    __slots__ = ("id", "succ", "occs", "kills", "simple", "span", "spans")

    def __init__(self, nid):
        self.id, self.succ, self.occs, self.kills, self.simple = nid, [], [], set(), False
        self.span = None        # token range of the statement's expression
        self.spans = []         # every expression's token range (initializers too)


# value ranges of the integer types (-char signed)
INT_RANGE = {"u8": (0, 255), "s8": (-128, 127), "u16": (0, 0xffff), "s16": (-0x8000, 0x7fff),
             "u32": (0, 0xffffffff), "s32": (-0x80000000, 0x7fffffff), "BOOL": (-0x80000000, 0x7fffffff),
             "fx32": (-0x80000000, 0x7fffffff), "int": (-0x80000000, 0x7fffffff),
             "signed int": (-0x80000000, 0x7fffffff), "signed": (-0x80000000, 0x7fffffff),
             "long": (-0x80000000, 0x7fffffff), "signed long": (-0x80000000, 0x7fffffff),
             "unsigned": (0, 0xffffffff), "unsigned int": (0, 0xffffffff), "unsigned long": (0, 0xffffffff),
             "short": (-0x8000, 0x7fff), "signed short": (-0x8000, 0x7fff), "unsigned short": (0, 0xffff),
             "char": (-128, 127), "signed char": (-128, 127), "unsigned char": (0, 255)}
UNSIGNED_INT = {"u32", "unsigned", "unsigned int", "unsigned long"}


def int_range(ty: str):
    return INT_RANGE.get(" ".join(w for w in ty.split() if w not in ("const", "register")))


def _number(t):
    if t is None or t.kind != "num":
        return None
    try:
        return int(t.text.rstrip("uUlL"), 0)
    except ValueError:
        return None


def _operand_end(t) -> bool:
    return t is not None and (t.kind in ("id", "num") or t.text in (")", "]"))


class Model:
    """FUNC in TEXT. vars, occs, webs (sets of occurrence ids), web_of,
    interfere (frozenset pairs of web indices) and pinned (webs that keep
    their variable)."""

    def __init__(self, text: str, func: str):
        self.text, self.func = text, func
        clean = blank_comments(text)
        found = None
        for cand in re.finditer(r"\b" + re.escape(func) + r"\s*\(", clean):
            k, d = cand.end(), 1
            while k < len(clean) and d:
                d += {"(": 1, ")": -1}.get(clean[k], 0)
                k += 1
            if re.match(r"\s*\{", clean[k:]):
                found = (cand.end(), k - 1, clean.index("{", k))
                break
        if found is None:
            raise Unsupported("no definition")
        p_open, p_close, b_open = found
        depth, k = 0, b_open
        while True:
            depth += {"{": 1, "}": -1}.get(clean[k], 0)
            if depth == 0:
                break
            k += 1
        self.toks = tokenize(clean, b_open, k + 1)
        self.vars, self.decls, self.occs, self.nodes = [], [], [], []
        self.blocks = []        # {open, close, body (first statement token), top, entry}
        self.pos, self.scopes, self.labels, self.gotos, self.cases = 0, [{}], {}, [], []
        self._params(clean[p_open:p_close])
        for v in self.vars:
            self.scopes[0][v.name] = v
        self.entry, self.exit = self._new(), self._new()
        body = self._block(top=True)
        if self.pos != len(self.toks):
            raise Unsupported("text after the body")
        self.entry.succ.append(body(self.exit, None, None))
        for node, label in self.gotos:
            if label not in self.labels:
                raise Unsupported(f"goto {label} without its label")
            node.succ.append(self.labels[label])
        self._analyse()

    # -- parsing
    def _new(self) -> Node:
        n = Node(len(self.nodes))
        self.nodes.append(n)
        return n

    def _peek(self, k=0):
        i = self.pos + k
        return self.toks[i] if i < len(self.toks) else None

    def _take(self, text=None) -> Tok:
        t = self._peek()
        if t is None or (text is not None and t.text != text):
            raise Unsupported(f"expected {text!r}, got {t!r}")
        self.pos += 1
        return t

    def _lookup(self, name):
        for sc in reversed(self.scopes):
            if name in sc:
                return sc[name]
        return None

    def _params(self, s: str):
        s = s.strip()
        if not s or s == "void":
            return
        for p in _split_top(s):
            mm = re.match(r"(.*?)([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*$", p.strip())
            if not mm or not mm.group(1).strip():
                raise Unsupported(f"param {p!r}")
            ty = " ".join(mm.group(1).replace("*", " * ").split())
            self.vars.append(Var(len(self.vars), mm.group(2), ty, bool(mm.group(3)), True,
                                 (0, 10 ** 9), None, False))

    def _is_decl_start(self) -> bool:
        t, n = self._peek(), self._peek(1)
        if t is None or n is None or t.kind != "id" or t.text in STMT_WORDS:
            return False
        if t.text in TYPE_WORDS:
            return True
        if self._lookup(t.text) is not None:
            return False
        if n.kind == "id":
            return True
        if n.text == "*":
            k = 1
            while self._peek(k) is not None and self._peek(k).text == "*":
                k += 1
            nn, n2 = self._peek(k), self._peek(k + 1)
            return nn is not None and nn.kind == "id" and n2 is not None and n2.text in (";", "=", ",", "[")
        return False

    def _span_to(self, stops):
        start, depth = self.pos, 0
        while True:
            t = self._peek()
            if t is None:
                raise Unsupported("unterminated expression")
            if depth == 0 and t.text in stops:
                return start, self.pos
            if t.text in "([{":
                depth += 1
            elif t.text in ")]}":
                depth -= 1
                if depth < 0:
                    raise Unsupported("unbalanced")
            self.pos += 1

    def _occ(self, node, i, v, kind):
        o = Occ(i, v, kind)
        o.node, o.id = node, len(self.occs)
        self.occs.append(o)
        node.occs.append(o)
        return o

    def _expr(self, a, b, node=None) -> Node:
        """Record the variables in tokens a..b on a node."""
        if node is None:
            node = self._new()
            node.span = (a, b)
        node.spans.append((a, b))
        risky = any(self.toks[i].text in ("?", "&&", "||") for i in range(a, b))
        defs = []
        for i in range(a, b):
            t = self.toks[i]
            if t.kind != "id":
                continue
            prev = self.toks[i - 1] if i > 0 else None
            if prev is not None and prev.text in (".", "->"):
                continue
            v = self._lookup(t.text)
            if v is None:
                continue
            nxt = self.toks[i + 1] if i + 1 < len(self.toks) else None
            pp = self.toks[i - 2] if i > 1 else None
            unary = prev is not None and not _operand_end(pp)
            if unary and prev.text == "&" and not (nxt is not None and nxt.text in ("->", "[")
                                                    and "*" in v.type.split() and not v.array):
                v.escaped = True        # &p->f and &p[i] take the pointee's address, not p's
            if unary and prev.text == "*":
                kind = "use"            # *p = x writes through p
            elif nxt is not None and nxt.text == "=":
                kind = "def"
            elif (nxt is not None and nxt.text in ASSIGN_OPS | {"++", "--"}) or \
                    (prev is not None and prev.text in ("++", "--")):
                kind = "usedef"
            else:
                kind = "use"
            o = self._occ(node, i, v, kind)
            if kind != "use":
                defs.append(o)
            if kind == "def" and not risky:
                node.kills.add(v.id)
        if len(defs) == 1 and defs[0].kind == "def" and defs[0].tok == a and not risky and \
                b - a >= 2 and self.toks[a + 1].text == "=":
            node.simple = True
        return node

    def _block(self, top=False):
        """`{ decls stmts }`: parsed now, returns wire(after, brk, cont)."""
        self._take("{")
        open_i = self.pos - 1
        self.scopes.append({})
        end = self._matching(open_i)
        decl_nodes = []
        while self._is_decl_start():
            decl_nodes.append(self._decl(top, end))
        rec = {"open": open_i, "close": end, "body": self.pos, "top": top, "entry": None}
        self.blocks.append(rec)
        stmts = []
        while self._peek() is not None and self._peek().text != "}":
            stmts.append(self._stmt())
        self._take("}")
        self.scopes.pop()

        def wire(after, brk, cont):
            nxt = after
            for st in reversed(stmts):
                nxt = st(nxt, brk, cont)
            for d in reversed(decl_nodes):
                d.succ.append(nxt)
                nxt = d
            rec["entry"] = nxt
            return nxt
        return wire

    def _matching(self, i):
        depth = 0
        for k in range(i, len(self.toks)):
            depth += {"{": 1, "}": -1}.get(self.toks[k].text, 0)
            if depth == 0:
                return k
        raise Unsupported("unbalanced braces")

    def _decl(self, top, end) -> Node:
        first = self.pos
        node = self._new()
        type_toks = []
        while True:
            t, nxt = self._peek(), self._peek(1)
            if t is None or nxt is None:
                raise Unsupported("declaration")
            if t.text == "(" and nxt.text == "*" and type_toks:
                return self._fnptr_decl(first, node, " ".join(type_toks), top, end)
            if t.text in ("{", "(", ";"):
                raise Unsupported("aggregate or function-pointer declaration")
            if t.text == "*":
                break
            if type_toks and t.kind == "id" and t.text not in TYPE_WORDS and \
                    type_toks[-1] not in ("struct", "union", "enum") and nxt.text in (";", "=", ",", "["):
                break
            type_toks.append(self._take().text)
        base = " ".join(type_toks)
        ids = []
        while True:
            stars = 0
            while self._peek().text == "*":
                self._take()
                stars += 1
            ni = self.pos
            name = self._take()
            if name.kind != "id":
                raise Unsupported("declarator")
            array = False
            if self._peek().text == "[":
                self._take("[")
                self._span_to(("]",))
                self._take("]")
                array = True
            ty = " ".join((base + " *" * stars).split())
            v = Var(len(self.vars), name.text, ty, array, False, (self.pos, end), len(self.decls), False)
            self.vars.append(v)
            ids.append(v.id)
            if self._peek().text == "=":
                v.init = True
                self._take("=")
                if self._peek().text == "{":
                    raise Unsupported("brace initializer")
                a, b = self._span_to((",", ";"))
                self._expr(a, b, node)
                self._occ(node, ni, v, "def")
                node.kills.add(v.id)
            self.scopes[-1][v.name] = v
            if self._peek().text == ",":
                self._take(",")
                continue
            self._take(";")
            break
        self.decls.append((first, self.pos - 1, ids, top))
        return node

    def _fnptr_decl(self, first, node, ret, top, end) -> Node:
        """`R (*name)(params) [= E];`, one declarator: a function pointer
        local. Its type is the whole declarator shape, so no other local can
        hold it, and it is pinned (escaped): roles never retypes, merges or
        hoists it. Calls through it are ordinary uses of name."""
        self._take("(")
        self._take("*")
        ni = self.pos
        name = self._take()
        if name.kind != "id":
            raise Unsupported("declarator")
        self._take(")")
        pa, pb = self._paren()
        params = "".join(t.text for t in self.toks[pa:pb])
        ty = f"{ret} (*)({params})"
        v = Var(len(self.vars), name.text, ty, False, False, (self.pos, end), len(self.decls), False)
        v.escaped = True
        self.vars.append(v)
        if self._peek().text == "=":
            v.init = True
            self._take("=")
            a, b = self._span_to((";",))
            self._expr(a, b, node)
            self._occ(node, ni, v, "def")
            node.kills.add(v.id)
        self.scopes[-1][v.name] = v
        if self._peek().text != ";":
            raise Unsupported("function-pointer declaration with several declarators")
        self._take(";")
        self.decls.append((first, self.pos - 1, [v.id], top))
        return node

    def _paren(self):
        self._take("(")
        a, b = self._span_to((")",))
        self._take(")")
        return a, b

    def _simple(self, node, to_exit=False):
        def wire(after, brk, cont):
            node.succ.append(self.exit if to_exit else after)
            return node
        return wire

    def _stmt(self):
        """One statement, parsed now; returns wire(after, brk, cont) giving
        its entry node."""
        t = self._peek()
        n1, n2 = self._peek(1), self._peek(2)
        if t.kind == "id" and t.text not in STMT_WORDS and n1 is not None and n1.text == ":" and \
                self._lookup(t.text) is None:
            name = self._take().text
            self._take(":")
            inner = None if self._peek().text == "}" else self._stmt()
            node = self._new()

            def wire(after, brk, cont):
                node.succ.append(inner(after, brk, cont) if inner else after)
                if name in self.labels:
                    raise Unsupported(f"label {name} twice")
                self.labels[name] = node
                return node
            return wire
        if t.text in ("case", "default"):
            kw = self._take().text
            if kw == "case":
                self._span_to((":",))
            self._take(":")
            inner = None if self._peek().text == "}" else self._stmt()
            node = self._new()

            def wire(after, brk, cont):
                node.succ.append(inner(after, brk, cont) if inner else after)
                if not self.cases:
                    raise Unsupported("case outside a switch")
                self.cases[-1].append((kw, node))
                return node
            return wire
        if t.text == "{":
            return self._block()
        if t.text == ";":
            self._take()
            return lambda after, brk, cont: after
        if t.text == "if":
            self._take()
            cond = self._expr(*self._paren())
            then = self._stmt()
            els = None
            if self._peek() is not None and self._peek().text == "else":
                self._take()
                els = self._stmt()

            def wire(after, brk, cont):
                cond.succ.append(then(after, brk, cont))
                cond.succ.append(els(after, brk, cont) if els else after)
                return cond
            return wire
        if t.text == "while":
            self._take()
            cond = self._expr(*self._paren())
            body = self._stmt()

            def wire(after, brk, cont):
                cond.succ.append(body(cond, after, cond))
                cond.succ.append(after)
                return cond
            return wire
        if t.text == "do":
            self._take()
            body = self._stmt()
            self._take("while")
            cond = self._expr(*self._paren())
            self._take(";")

            def wire(after, brk, cont):
                entry = body(cond, after, cond)
                cond.succ.append(entry)
                cond.succ.append(after)
                return entry
            return wire
        if t.text == "for":
            self._take()
            self._take("(")
            init = self._expr(*self._span_to((";",)))
            self._take(";")
            cond = self._expr(*self._span_to((";",)))
            self._take(";")
            step = self._expr(*self._span_to((")",)))
            self._take(")")
            body = self._stmt()

            def wire(after, brk, cont):
                init.succ.append(cond)
                cond.succ.append(body(step, after, step))
                cond.succ.append(after)
                step.succ.append(cond)
                return init
            return wire
        if t.text == "switch":
            self._take()
            cond = self._expr(*self._paren())
            body = self._stmt()

            def wire(after, brk, cont):
                self.cases.append([])
                body(after, after, cont)
                cs = self.cases.pop()
                for kw, n in cs:
                    cond.succ.append(n)
                if not any(kw == "default" for kw, _ in cs):
                    cond.succ.append(after)
                return cond
            return wire
        if t.text in ("break", "continue"):
            kw = self._take().text
            self._take(";")
            node = self._new()

            def wire(after, brk, cont):
                tgt = brk if kw == "break" else cont
                if tgt is None:
                    raise Unsupported(f"{kw} outside a loop or switch")
                node.succ.append(tgt)
                return node
            return wire
        if t.text == "return":
            self._take()
            node = self._expr(*self._span_to((";",)))
            self._take(";")
            return self._simple(node, to_exit=True)
        if t.text == "goto":
            self._take()
            label = self._take().text
            self._take(";")
            node = self._new()

            def wire(after, brk, cont):
                self.gotos.append((node, label))
                return node
            return wire
        if self._is_decl_start():
            raise Unsupported("declaration after a statement")
        node = self._expr(*self._span_to((";",)))
        self._take(";")
        return self._simple(node)

    # -- analysis
    def _analyse(self):
        nodes, occ = self.nodes, self.occs
        self.entry_def = {}
        for v in self.vars:
            o = self._occ(self.entry, -1, v, "def")
            self.entry_def[v.id] = o.id
            self.entry.kills.add(v.id)
        defs_of = {}
        for o in occ:
            if o.kind != "use":
                defs_of.setdefault(o.var.id, set()).add(o.id)
        preds = {n.id: [] for n in nodes}
        for n in nodes:
            for s in n.succ:
                preds[s.id].append(n.id)
        # reaching definitions
        gen, kill = {}, {}
        for n in nodes:
            g = {o.id for o in n.occs if o.kind != "use"}
            k = set()
            for vid in n.kills:
                k |= defs_of[vid]
            gen[n.id], kill[n.id] = g, k - g
        rin = {n.id: set() for n in nodes}
        rout = {n.id: set(gen[n.id]) for n in nodes}
        changed = True
        while changed:
            changed = False
            for n in nodes:
                i = set()
                for p in preds[n.id]:
                    i |= rout[p]
                rin[n.id] = i
                o = gen[n.id] | (i - kill[n.id])
                if o != rout[n.id]:
                    rout[n.id] = o
                    changed = True
        self.reach_in, self.reach_out = rin, rout
        # webs
        parent = list(range(len(occ)))

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a, b):
            a, b = find(a), find(b)
            if a != b:
                parent[max(a, b)] = min(a, b)
        for n in nodes:
            same = {}
            for o in n.occs:
                if o.tok >= 0 and o.kind != "use":
                    same.setdefault(o.var.id, []).append(o.id)
            for o in n.occs:
                if o.tok < 0 or o.kind == "def":
                    continue
                for d in rin[n.id]:
                    if occ[d].var.id == o.var.id:
                        union(o.id, d)
                # within one statement a use may read a definition made
                # earlier in it; only `v = E;` rules that out
                if not n.simple or o.kind == "usedef":
                    for d in same.get(o.var.id, ()):
                        union(o.id, d)
            # several definitions of one variable in one statement: one web
            for ds in same.values():
                for d in ds[1:]:
                    union(ds[0], d)
        roots, self.web_of, self.webs = {}, {}, []
        for o in occ:
            r = find(o.id)
            if r not in roots:
                roots[r] = len(self.webs)
                self.webs.append(set())
            self.web_of[o.id] = roots[r]
            self.webs[roots[r]].add(o.id)
        # liveness
        uses = {n.id: {o.var.id for o in n.occs if o.kind != "def" and o.tok >= 0} for n in nodes}
        lin = {n.id: set() for n in nodes}
        lout = {n.id: set() for n in nodes}
        changed = True
        while changed:
            changed = False
            for n in reversed(nodes):
                o_ = set()
                for s in n.succ:
                    o_ |= lin[s.id]
                i_ = uses[n.id] | (o_ - n.kills)
                if o_ != lout[n.id] or i_ != lin[n.id]:
                    lout[n.id], lin[n.id] = o_, i_
                    changed = True
        self.live_in, self.live_out = lin, lout
        # interference
        self.interfere = set()
        for n in nodes:
            for o in n.occs:
                if o.kind == "use":
                    continue
                w = self.web_of[o.id]
                others = set(lout[n.id])
                if not n.simple:
                    others |= lin[n.id] | uses[n.id]
                others.discard(o.var.id)
                for d in rout[n.id] | rin[n.id]:
                    if occ[d].var.id in others:
                        w2 = self.web_of[d]
                        if w2 != w:
                            self.interfere.add(frozenset((w, w2)))
        # webs that keep their variable
        self.pinned = set()
        for vid, d in self.entry_def.items():
            web = self.web_of[d]
            if any(occ[x].tok >= 0 for x in self.webs[web]):
                self.pinned.add(web)      # a parameter's value, or an uninitialized read
        for wi, web in enumerate(self.webs):
            v = occ[next(iter(web))].var
            words = v.type.split()
            scalar = "*" in words or bool(set(words) & {"u8", "s8", "u16", "s16", "u32", "s32", "int", "char",
                                                         "short", "long", "unsigned", "signed", "BOOL", "fx32"})
            if v.array or v.escaped or "volatile" in words or "static" in words or not scalar:
                self.pinned.add(wi)
            if v.init and v.decl is not None:
                a, b = self.decls[v.decl][0], self.decls[v.decl][1]
                if any(occ[x].tok >= 0 and a <= occ[x].tok <= b and occ[x].var is v for x in web):
                    self.pinned.add(wi)  # holds the declaration's initializer

    # -- queries
    def web_var(self, w: int) -> Var:
        return self.occs[next(iter(self.webs[w]))].var

    def real_webs(self) -> list:
        return [i for i, w in enumerate(self.webs) if any(self.occs[x].tok >= 0 for x in w)]

    def movable(self) -> list:
        return [w for w in self.real_webs() if w not in self.pinned]

    def in_scope(self, w: int, v: Var) -> bool:
        return all(v.scope[0] <= self.occs[x].tok <= v.scope[1] for x in self.webs[w] if self.occs[x].tok >= 0)

    def top_vars(self) -> list:
        """Top-level declared variables in source order (one per declaration)."""
        out = []
        for a, b, ids, top in self.decls:
            if top:
                if len(ids) != 1:
                    raise Unsupported("split top-level declarations first")
                out.append(ids[0])
        return out

    # -- value ranges and other holders
    def _expr_range(self, a: int, b: int, ty: str):
        """Range of the value of tokens a..b before it is stored, or None
        when it cannot tell (the store may then truncate it)."""
        full = None
        toks = self.toks
        while b - a >= 2 and toks[a].text == "(" and self._close(a) == b - 1:
            a, b = a + 1, b - 1
        if b - a == 1:
            n = _number(toks[a])
            if n is not None:
                return (n, n)
            v = self._lookup_at(toks[a].text, a)
            if v is not None and int_range(v.type):
                return int_range(v.type)
            return None
        # (T)E
        if toks[a].text == "(":
            c = self._close(a)
            inner = " ".join(t.text for t in toks[a + 1:c])
            if c < b - 1 and int_range(inner):
                return int_range(inner)
        # E & C at the top level
        depth = 0
        for i in range(a, b):
            t = toks[i]
            depth += t.text in "([" and 1 or 0
            depth -= t.text in ")]" and 1 or 0
            if depth == 0 and t.text == "&" and i > a and _operand_end(toks[i - 1]):
                for k in (i + 1, i - 1):
                    n = _number(toks[k])
                    if n is not None and n >= 0 and (k == i + 1 and i + 2 == b or k == i - 1 and i - 1 == a):
                        return (0, n)
        return full

    def _close(self, i: int) -> int:
        depth = 0
        for k in range(i, len(self.toks)):
            depth += {"(": 1, ")": -1, "[": 1, "]": -1}.get(self.toks[k].text, 0)
            if depth == 0:
                return k
        return len(self.toks)

    def _lookup_at(self, name: str, i: int):
        best = None
        for v in self.vars:
            if v.name == name and v.scope[0] <= i <= v.scope[1]:
                if best is None or v.scope[0] >= best.scope[0]:
                    best = v
        return best

    def web_range(self, w: int):
        """Range of every value web w is given, known only when each
        definition is `v = E;` with E's range known and inside v's type, so
        no store truncates (None otherwise)."""
        v = self.web_var(w)
        full = int_range(v.type)
        if full is None:
            return None
        lo, hi = None, None
        for x in self.webs[w]:
            o = self.occs[x]
            if o.kind == "use":
                continue
            n = o.node
            if o.tok < 0 or o.kind == "usedef" or not n.simple or n.span is None:
                return None
            r = self._expr_range(n.span[0] + 2, n.span[1], v.type)
            if r is None or r[0] < full[0] or r[1] > full[1]:
                return None
            lo = r[0] if lo is None else min(lo, r[0])
            hi = r[1] if hi is None else max(hi, r[1])
        return (lo, hi) if lo is not None else None

    # -- expression trees (for the use checks below)
    BIN_PREC = {"||": 4, "&&": 5, "|": 6, "^": 7, "&": 8, "==": 9, "!=": 9, "<": 10, ">": 10,
                "<=": 10, ">=": 10, "<<": 11, ">>": 11, "+": 12, "-": 12, "*": 13, "/": 13, "%": 13}

    def _tree(self, a: int, b: int):
        """Parse tokens a..b; returns {token index: (parent, role)} chains
        as a dict leaf -> list of (kind, op, role) from the leaf up."""
        key = (a, b)
        cache = self.__dict__.setdefault("_trees", {})
        if key in cache:
            return cache[key]
        toks = self.toks
        pos = [a]
        parent = {}             # node id -> (parent id, role)
        info = {}               # node id -> (kind, op)
        leaves = {}             # token index -> node id
        counter = [0]

        def mk(kind, op):
            counter[0] += 1
            info[counter[0]] = (kind, op)
            return counter[0]

        def link(child, par, role):
            parent[child] = (par, role)

        def peek(k=0):
            i = pos[0] + k
            return toks[i] if i < b else None

        def take(text=None):
            t = peek()
            if t is None or (text is not None and t.text != text):
                raise Unsupported("expression")
            pos[0] += 1
            return t

        def is_cast():
            # ( type-words or a non-variable name, then *s, then ) and an operand
            if peek() is None or peek().text != "(":
                return False
            k = 1
            t = peek(k)
            if t is None or t.kind != "id":
                return False
            if t.text not in TYPE_WORDS and self._lookup_at(t.text, pos[0] + k) is not None:
                return False
            while peek(k) is not None and (peek(k).text in TYPE_WORDS or peek(k).text == "*" or
                                           (peek(k).kind == "id" and self._lookup_at(peek(k).text, pos[0] + k) is None)):
                k += 1
            if peek(k) is None or peek(k).text != ")":
                return False
            nxt = peek(k + 1)
            return nxt is not None and (nxt.kind in ("id", "num") or nxt.text in ("(", "-", "~", "!", "*", "&", "+"))

        def primary():
            t = peek()
            if t is None:
                raise Unsupported("expression")
            if t.text == "(":
                take("(")
                n = expr()
                take(")")
                return n
            if t.kind in ("id", "num") or t.text.startswith(("'", '"')):
                i = pos[0]
                take()
                n = mk("leaf", t.text)
                leaves[i] = n
                return n
            raise Unsupported(f"expression at {t.text!r}")

        def postfix():
            n = primary()
            while True:
                t = peek()
                if t is None:
                    return n
                if t.text == "[":
                    take("[")
                    idx = expr()
                    take("]")
                    m = mk("index", "[]")
                    link(n, m, "base")
                    link(idx, m, "index")
                    n = m
                elif t.text == "(":
                    take("(")
                    m = mk("call", "()")
                    link(n, m, "fn")
                    if peek() is not None and peek().text != ")":
                        while True:
                            arg = assign()
                            link(arg, m, "arg")
                            if peek() is not None and peek().text == ",":
                                take(",")
                                continue
                            break
                    take(")")
                    n = m
                elif t.text in (".", "->"):
                    take()
                    take()
                    m = mk("member", t.text)
                    link(n, m, "base")
                    n = m
                elif t.text in ("++", "--"):
                    take()
                    m = mk("unary", "post" + t.text)
                    link(n, m, "operand")
                    n = m
                else:
                    return n

        def unary():
            t = peek()
            if t is None:
                raise Unsupported("expression")
            if is_cast():
                take("(")
                while peek().text != ")":
                    take()
                take(")")
                m = mk("cast", "cast")
                link(unary(), m, "operand")
                return m
            if t.text in ("-", "+", "!", "~", "*", "&", "++", "--"):
                take()
                m = mk("unary", t.text)
                link(unary(), m, "operand")
                return m
            if t.text == "sizeof":
                take()
                m = mk("cast", "sizeof")          # its operand is not evaluated
                if peek() is not None and peek().text == "(" and is_cast():
                    take("(")
                    while peek().text != ")":
                        take()
                    take(")")
                    return m
                link(unary(), m, "operand")
                return m
            return postfix()

        def binary(min_prec):
            left = unary()
            while True:
                t = peek()
                if t is None or t.text not in self.BIN_PREC or self.BIN_PREC[t.text] < min_prec:
                    return left
                op = t.text
                take()
                right = binary(self.BIN_PREC[op] + 1)
                m = mk("bin", op)
                link(left, m, "left")
                link(right, m, "right")
                left = m

        def cond():
            c = binary(4)
            if peek() is not None and peek().text == "?":
                take("?")
                x = expr()
                take(":")
                y = cond()
                m = mk("cond", "?:")
                link(c, m, "test")
                link(x, m, "branch")
                link(y, m, "branch")
                return m
            return c

        def assign():
            left = cond()
            t = peek()
            if t is not None and (t.text == "=" or t.text in ASSIGN_OPS):
                take()
                right = assign()
                m = mk("assign", t.text)
                link(left, m, "lhs")
                link(right, m, "rhs")
                return m
            return left

        def expr():
            n = assign()
            while peek() is not None and peek().text == ",":
                take(",")
                r = assign()
                m = mk("comma", ",")
                link(n, m, "left")
                link(r, m, "right")
                n = m
            return n

        if a < b:
            root = expr()
            if pos[0] != b:
                raise Unsupported("expression tail")
        out = {}
        for i, n in leaves.items():
            chain = []
            cur = n
            while cur in parent:
                par, role = parent[cur]
                kind, op = info[par]
                chain.append((kind, op, role, info[cur][0]))
                cur = par
            out[i] = chain
        cache[key] = out
        return out

    def _use_safe(self, o: Occ, rng, arithmetic: bool) -> bool:
        """Whether this use computes the same with the value in the other
        type. The value is the same (its range fits both); what may differ
        is the type it gives the expression around it. Walk up from the
        use: casts, stores, call arguments, indexes, equality and truth
        tests take the value or its bits; with `arithmetic` (the new type
        is u32, whose arithmetic keeps the same low bits and cannot
        overflow) + - * & | ^ << ~ pass the type on; / % >> and ordered
        comparisons on a passed-on type are unsafe, except the use itself
        (a non-negative value) shifted right or compared with a
        non-negative constant."""
        span = next(((a, b) for a, b in o.node.spans if a <= o.tok < b), None)
        if span is None:
            return False
        try:
            chain = self._tree(*span).get(o.tok)
        except Unsupported:
            return False
        if chain is None:
            return False
        direct = True           # still the use itself, not an expression over it
        toks = self.toks
        for kind, op, role, child_kind in chain:
            if kind == "cast":
                return True
            if kind == "call":
                return role == "arg"
            if kind == "index":
                return role == "index"
            if kind == "member":
                return False
            if kind == "assign":
                if role == "rhs":
                    return op not in ("/=", "%=", ">>=")
                return False
            if kind == "comma":
                if role == "left":
                    return True
                continue
            if kind == "cond":
                if role == "test":
                    return True
                if not arithmetic:
                    return False
                direct = False
                continue
            if kind == "unary":
                if op == "!":
                    return True
                if op in ("~", "+") or (op == "-" and arithmetic):
                    direct = False
                    continue
                return False
            if kind == "bin":
                if op in ("&&", "||", "==", "!="):
                    return True
                if op in ("<", ">", "<=", ">="):
                    if not direct or rng[0] < 0:
                        return False
                    # the other side: a non-negative literal
                    i = o.tok
                    other = toks[i + 2] if role == "left" else toks[i - 2]
                    n = _number(other)
                    sep = toks[i + 1] if role == "left" else toks[i - 1]
                    return sep.text == op and n is not None and n >= 0
                if op in ("<<", ">>") and role == "right":
                    return True
                if op in ("&", "|", "^"):
                    direct = False      # cannot overflow; same bits in either type
                    continue
                if op == "<<" and not arithmetic:
                    # into int: only a known shift of the use itself that stays below 2**31
                    i = o.tok
                    k = _number(toks[i + 2]) if toks[i + 1].text == "<<" else None
                    if direct and k is not None and rng[0] >= 0 and rng[1] << k < 0x80000000:
                        direct = False
                        continue
                    return False
                if op == ">>":
                    if direct and rng[0] >= 0 and arithmetic:
                        direct = False
                        continue
                    return False
                if op in ("/", "%"):
                    return False
                if arithmetic:
                    direct = False
                    continue
                return False
            return False
        return True             # the whole statement: discarded, a condition or returned

    def can_hold(self, w: int, ty: str) -> bool:
        """Whether a variable of type ty can hold web w without changing
        what the program computes (same type, a value-preserving integer
        type, or another pointer type with casts)."""
        src = self.web_var(w).type
        if ty == src:
            return True
        occs = [self.occs[x] for x in self.webs[w] if self.occs[x].tok >= 0]
        if "*" in src.split() and "*" in ty.split():
            # defs must be `v = E;` so E can be cast; no ++/--
            return all(o.kind == "use" or (o.kind == "def" and o.node.simple and o.node.span is not None
                                            and o.tok == o.node.span[0]) for o in occs)
        r_dst = int_range(ty)
        rng = self.web_range(w)
        if r_dst is None or rng is None or not (r_dst[0] <= rng[0] and rng[1] <= r_dst[1]):
            return False
        norm = lambda t: " ".join(x for x in t.split() if x not in ("const", "register"))
        src_u, dst_u = norm(src) in UNSIGNED_INT, norm(ty) in UNSIGNED_INT
        if src_u == dst_u:
            return True             # both promote to int, or both are unsigned int
        # to u32: its arithmetic keeps the same bits; from u32 to an int type:
        # only where no arithmetic sees the new type (int could overflow)
        return all(self._use_safe(o, rng, arithmetic=dst_u) for o in occs if o.kind == "use")

    def hoist(self, vid: int, name: str) -> str:
        """The source with block variable vid declared at the top as `name`:
        `T x = E;` becomes `name = E;`, `T x;` goes away."""
        v = self.vars[vid]
        a, b, ids, top = self.decls[v.decl]
        if top or len(ids) != 1 or v.array or v.escaped:
            raise Unsupported("not a single block-level scalar declaration")
        toks, text = self.toks, self.text
        edits = []
        name_tok = next(o.tok for o in self.occs if o.var is v and o.tok >= 0 and a <= o.tok <= b) \
            if v.init else None
        if v.init:
            edits.append((toks[a].start, toks[name_tok].end, name))
        else:
            ls = text.rfind("\n", 0, toks[a].start) + 1
            le = text.find("\n", toks[b].end)
            if text[ls:toks[a].start].strip() == "" and text[toks[b].end:le].strip() == "":
                edits.append((ls, le + 1, ""))
            else:
                edits.append((toks[a].start, toks[b].end, ""))
        for o in self.occs:
            if o.var is v and o.tok >= 0 and o.tok != name_tok:
                edits.append((toks[o.tok].start, toks[o.tok].end, name))
        tops = [d for d in self.decls if d[3]]
        if not tops:
            raise Unsupported("no top-level declarations")
        last = toks[tops[-1][1]]
        ls = text.rfind("\n", 0, toks[tops[-1][0]].start) + 1
        indent = text[ls:toks[tops[-1][0]].start]
        decl = f"{v.type}{name}" if v.type.endswith("*") else f"{v.type} {name}"
        edits.append((last.end, last.end, f"\n{indent}{decl};"))
        edits.sort()
        out, pos = [], 0
        for s_, e, r in edits:
            out.append(text[pos:s_])
            out.append(r)
            pos = e
        out.append(text[pos:])
        return "".join(out)

    def sinkable(self) -> list:
        """(variable id, block index) for top-level scalars every use of
        which lies in one inner block, dead on entry to it: declared there
        instead, each pass through the block starts it afresh, which it
        does already."""
        out = []
        for v in self.vars:
            if v.decl is None or not self.decls[v.decl][3] or v.init or v.array or v.escaped:
                continue
            if int_range(v.type) is None and "*" not in v.type.split():
                continue
            toks = [o.tok for o in self.occs if o.var is v and o.tok >= 0]
            a, b = self.decls[v.decl][0], self.decls[v.decl][1]
            toks = [t for t in toks if not (a <= t <= b)]
            if not toks:
                continue
            inner = [k for k, bl in enumerate(self.blocks) if not bl["top"] and
                     all(bl["body"] <= t < bl["close"] for t in toks)]
            if not inner:
                continue
            k = max(inner, key=lambda i: self.blocks[i]["body"])
            bl = self.blocks[k]
            entry = bl["entry"]
            if entry is None or v.id in self.live_in[entry.id]:
                continue
            if any(w.name == v.name and w is not v and bl["open"] <= (w.scope[0]) <= bl["close"]
                   for w in self.vars):
                continue            # the block or one inside it declares the name already
            out.append((v.id, k))
        return out

    def sink(self, vid: int, k: int, merge: bool = False) -> str:
        """The source with top-level variable vid declared at the top of
        block k instead; with `merge`, a leading `v = E;` there becomes
        `T v = E;`."""
        v, bl = self.vars[vid], self.blocks[k]
        text, toks = self.text, self.toks
        a, b, ids, top = self.decls[v.decl]
        edits = []
        ls = text.rfind("\n", 0, toks[a].start) + 1
        le = text.find("\n", toks[b].end)
        edits.append((ls, le + 1, "") if text[ls:toks[a].start].strip() == "" and
                     text[toks[b].end:le].strip() == "" else (toks[a].start, toks[b].end, ""))
        first = toks[bl["body"]]
        line_start = text.rfind("\n", 0, first.start) + 1
        indent = text[line_start:first.start] if not text[line_start:first.start].strip() else ""
        decl = f"{v.type}{v.name}" if v.type.endswith("*") else f"{v.type} {v.name}"
        lead = next((n for n in self.nodes if n.span is not None and n.simple and n.span[0] == bl["body"]), None)
        if merge and lead is not None and toks[bl["body"]].text == v.name:
            edits.append((first.start, first.start, decl.rsplit(v.name, 1)[0]))
        else:
            edits.append((first.start, first.start, f"{decl};\n{indent}"))
        edits.sort()
        out, pos = [], 0
        for s_, e, r in edits:
            out.append(text[pos:s_])
            out.append(r)
            pos = e
        out.append(text[pos:])
        return "".join(out)

    def hoistable(self) -> list:
        return [v.id for v in self.vars if v.decl is not None and not self.decls[v.decl][3]
                and len(self.decls[v.decl][2]) == 1 and not v.array and not v.escaped
                and (int_range(v.type) is not None or "*" in v.type.split())]

    def init_names(self) -> list:
        """Top-level variables declared with an initializer, in source
        order: an initializer can read the ones before it, so they keep
        that order (the others may move)."""
        return [self.vars[d[2][0]].name for d in self.decls
                if d[3] and any(self.vars[i].init for i in d[2])]

    # -- emission
    def emit(self, assign: dict, order: list, fresh: dict, types: dict = None) -> str:
        """The source with web w's occurrences renamed to assign[w], the
        top-level declarations in `order` (variable names; names in `fresh`
        are new variables of the given type)."""
        rename, inserts = {}, []
        types = types or {}
        for w, name in assign.items():
            src = self.web_var(w).type
            dst = fresh.get(name) or types.get(name, src)
            cast = dst != src and "*" in src.split() and "*" in dst.split()
            for x in self.webs[w]:
                o = self.occs[x]
                if o.tok < 0:
                    continue
                if cast and o.kind == "use":
                    rename[o.tok] = f"(({src}){name})"
                else:
                    rename[o.tok] = name
                if cast and o.kind == "def":
                    a, b = o.node.span
                    inserts.append((self.toks[a + 2].start, self.toks[a + 2].start, f"({dst})("))
                    inserts.append((self.toks[b - 1].end, self.toks[b - 1].end, ")"))
        text, toks = self.text, self.toks
        edits = list(inserts)
        inits = self.init_names()
        if [n for n in order if n in set(inits)] != inits:
            raise ValueError("initialized declarations out of order")
        tops = [d for d in self.decls if d[3]]
        if tops:
            a, b = toks[tops[0][0]].start, toks[tops[-1][1]].end
            line_start = text.rfind("\n", 0, a) + 1
            indent = text[line_start:a] if not text[line_start:a].strip() else "    "
            by_name = {self.vars[d[2][0]].name: d for d in tops}
            lines = []
            for name in order:
                if name in fresh:
                    ty = fresh[name]
                    lines.append(f"{ty}{name};" if ty.endswith("*") else f"{ty} {name};")
                    continue
                d = by_name[name]
                lines.append(self._renamed(d[0], d[1], rename))
            edits.append((a, b, ("\n" + indent).join(lines)))
            top_range = (tops[0][0], tops[-1][1])
        else:
            top_range = (-1, -2)
        for i, name in rename.items():
            if not (top_range[0] <= i <= top_range[1]):
                edits.append((toks[i].start, toks[i].end, name))
        edits.sort()
        out, pos = [], 0
        for s, e, r in edits:
            if s < pos:
                raise ValueError("overlapping edits")
            out.append(text[pos:s])
            out.append(r)
            pos = e
        out.append(text[pos:])
        return collapse_casts("".join(out))

    def _renamed(self, a: int, b: int, rename: dict) -> str:
        """Source text of tokens a..b with renamed tokens replaced."""
        out, pos = [], self.toks[a].start
        for i in range(a, b + 1):
            if i in rename:
                t = self.toks[i]
                out.append(self.text[pos:t.start])
                out.append(rename[i])
                pos = t.end
        out.append(self.text[pos:self.toks[b].end])
        return "".join(out)


def expand_macros(text: str, func: str) -> str:
    """FUNC's body with the file's macros expanded in place, as the
    preprocessor would (the definitions stay), where it matters for the
    analysis: function-like macros that are statements or write or take
    the address of their arguments (so each expansion's variables can be
    chosen separately and no definition is hidden), and any macro whose
    body names one of the function's own variables. Pure expression macros
    over their arguments stay as written; their uses parse as calls."""
    flat = re.sub(r"\\\n", " ", blank_comments(text))
    fmacros, omacros = {}, {}
    for m in re.finditer(r"^\s*#\s*define\s+([A-Za-z_]\w*)(\(([^)]*)\))?(.*)$", flat, re.M):
        if m.group(2) is not None and flat[m.end(1):m.end(1) + 1] == "(":
            fmacros[m.group(1)] = ([p.strip() for p in m.group(3).split(",") if p.strip()], m.group(4).strip())
        else:
            omacros[m.group(1)] = ((m.group(2) or "") + m.group(4)).strip()
    dm = re.search(r"\b" + re.escape(func) + r"\s*\([^;{]*\)\s*\{", text)
    if not dm or not (fmacros or omacros):
        return text
    head, body = text[:dm.end()], text[dm.end():]
    try:
        local = {v.name for v in Model(text, func).vars}
    except (Unsupported, ValueError, IndexError, KeyError):
        local = None
    idents = lambda t: set(re.findall(r"[A-Za-z_]\w*", t))
    macros = {}
    for name, (params, rep) in fmacros.items():
        free = idents(rep) - set(params)
        if local is None or not _keep_macro(params, rep) or free & local:
            macros[name] = (params, rep)
    objs = {n: r for n, r in omacros.items() if local is None or idents(r) & local}
    for name, rep in objs.items():
        if name in idents(body):
            body = re.sub(r"\b" + re.escape(name) + r"\b(?!\s*\()", lambda _: f"({rep})", body)
    for _ in range(64):
        hit = None
        for name, (params, rep) in macros.items():
            m = re.search(r"\b" + re.escape(name) + r"\s*\(", body)
            if m and (hit is None or m.start() < hit[1].start()):
                hit = (name, m)
        if hit is None:
            break
        name, m = hit
        params, rep = macros[name]
        k, d = m.end(), 1
        while k < len(body) and d:
            d += {"(": 1, ")": -1}.get(body[k], 0)
            k += 1
        args = [x.strip() for x in _split_top(body[m.end():k - 1])]
        if len(args) != len(params) and not (params == [] and args == [""]):
            raise Unsupported(f"macro {name} arguments")
        for p, x in zip(params, args):
            rep = re.sub(r"\b" + re.escape(p) + r"\b", lambda _: x, rep)
        end = k + 1 if body[k:k + 1] == ";" and rep.rstrip().endswith("}") else k
        body = body[:m.start()] + rep + body[end:]
    return head + body


def _keep_macro(params: list, body: str) -> bool:
    """A pure expression macro, left unexpanded (its uses parse as calls):
    no statements, and nothing that writes or takes the address of a
    parameter or anything else."""
    if body.startswith(("{", "do")) or ";" in body:
        return False
    rest = re.sub(r"==|!=|<=|>=|->", " ", body)
    if "=" in rest or "++" in rest or "--" in rest:
        return False
    for p in params:
        if re.search(r"&\s*\(*\s*" + re.escape(p) + r"\b", rest):
            return False
    return True


CAST_T = r"[A-Za-z_][\w ]*\*+"
OPERAND_RE = re.compile(r"[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]]*\])*$")


def _close(text: str, i: int) -> int:
    """Index of the parenthesis closing the one at text[i], or -1."""
    depth = 0
    for k in range(i, len(text)):
        depth += {"(": 1, ")": -1}.get(text[k], 0)
        if depth == 0:
            return k
    return -1


def _one_operand(e: str) -> bool:
    """e is one postfix operand (x, p->f, a[i].g) or one parenthesized
    group: nothing a cast in front of it could bind less tightly than."""
    e = e.strip()
    if e.startswith("("):
        return _close(e, 0) == len(e) - 1
    return bool(OPERAND_RE.match(e))


def _outer_cast_of_cast(text: str) -> str:
    """(A *)((B *)E) -> (A *)(E) where the parenthesized group is exactly
    the cast of one operand; (A *)((u8 *)p + 4) keeps its inner cast (it
    scales the addition)."""
    pat = re.compile(r"\((" + CAST_T + r")\)\(")
    out, pos = [], 0
    for m in pat.finditer(text):
        if m.start() < pos:
            continue
        g = m.end() - 1
        end = _close(text, g)
        if end < 0:
            continue
        inner = text[g + 1:end].strip()
        while inner.startswith("(") and _close(inner, 0) == len(inner) - 1 and \
                not re.match(r"\(" + CAST_T + r"\)", inner):
            inner = inner[1:-1].strip()
        im = re.match(r"\((" + CAST_T + r")\)", inner)
        if not im or not _one_operand(inner[im.end():]):
            continue
        out.append(text[pos:m.start()])
        out.append(f"({m.group(1)})({inner[im.end():].strip()})")
        pos = end + 1
    out.append(text[pos:])
    return "".join(out)


def collapse_casts(text: str) -> str:
    """((A *)((B *)x)) -> ((A *)x) and (A *)((B *)E) -> (A *)(E) for one
    operand E: a pointer converted twice is the pointer converted once
    (object pointers on this target); then (A *)(x) -> (A *)x. A cast
    applied before pointer arithmetic is kept: (A *)((u8 *)p + 4) is not
    (A *)(p + 4)."""
    rules = [
        (re.compile(r"\(\((" + CAST_T + r")\)\(\((" + CAST_T + r")\)([A-Za-z_]\w*)\)\)"),
         lambda m: f"(({m.group(1)}){m.group(3)})"),
        (re.compile(r"\((" + CAST_T + r")\)\(([A-Za-z_]\w*)\)"),
         lambda m: f"({m.group(1)}){m.group(2)}"),
    ]
    while True:
        new = _outer_cast_of_cast(text)
        for pat, fn in rules:
            new = pat.sub(fn, new)
        if new == text:
            return text
        text = new


def _split_top(s: str) -> list:
    out, d, cur = [], 0, ""
    for ch in s:
        if ch == "," and d == 0:
            out.append(cur)
            cur = ""
            continue
        d += ch in "([{"
        d -= ch in ")]}"
        cur += ch
    out.append(cur)
    return out


def main(argv) -> int:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from match import load_symbols, source_path
    func = argv[0]
    path = Path(argv[1]) if len(argv) > 1 else source_path(load_symbols()[func])
    m = Model(path.read_text(), func)
    real, mov = m.real_webs(), m.movable()
    print(f"{func}: {len(m.vars)} variables, {len(m.nodes)} nodes, {len(real)} webs, {len(mov)} movable, "
          f"{len(m.interfere)} interfering pairs")
    for w in real:
        v = m.web_var(w)
        lines = sorted({m.text.count("\n", 0, m.toks[m.occs[x].tok].start) + 1
                        for x in m.webs[w] if m.occs[x].tok >= 0})
        print(f"  web {w}: {v.name} ({v.type}){' pinned' if w in m.pinned else ''} lines {lines}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
