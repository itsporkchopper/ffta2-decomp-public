#!/usr/bin/env python3
"""What each C source says about its function, read from the clang AST,
for the naming tools.

    namefacts.py build [-j N]     parse every C source that changed since
                                  the cache was written
    namefacts.py show FUNC        the facts of one function

Library use: `facts = namefacts.load()` gives {function name: fact dict}
(it refreshes the cache first). A fact dict has:

    ret, params     the definition's return type and [name, type] pairs
    shape, detail   what the whole body is, when it is one statement:
                      stub      no statements
                      const     returns a literal
                      thunk     calls one function with its own parameters
                      forward   calls one function with parameters and
                                literals
                      getter    returns a global, a field or an element
                      setter    stores a parameter or a literal there
                      callget   returns a field of one call's result
                      other     anything else (detail is empty)
    calls           [callee, [argument, ...]] in source order; an argument
                    is `param:NAME`, `int:N`, `sym:NAME` (a global),
                    `addr:NAME` (a function's address), `call:NAME`,
                    `field:PATH` or `expr`
    passed          where a function's address goes when the body does
                    not call it: [function, how], how being
                    `arg:CALLEE:INDEX`, `store:PATH`, `return` or `other`
    reads, writes   globals the body reads and assigns (base symbol names)

Exact: these are the source's own statements, and the source matches the
ROM for every registered function. Approximate: a shape describes the C
as written (a macro or a cast can hide one), a path is the expression
text with the file's private field names, and an unmatched draft's facts
are only as good as the draft. Assembly sources have no facts.

The cache is build/research/names/facts.json, keyed by each file's name
and content, so every worktree shares it. Read-only for the repository.
"""
from __future__ import annotations
import concurrent.futures
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT  # noqa: E402

CLANG = "/usr/bin/clang"
CACHE = ROOT / "build" / "research" / "names" / "facts.json"
VERSION = 4
CASTS = ("ImplicitCastExpr", "ParenExpr", "CStyleCastExpr", "ConstantExpr")


def clang_tree(path: Path, root: Path):
    cmd = [CLANG, "-x", "c", "-target", "armv5te-none-eabi", "-fno-builtin", "-Wno-everything",
           "-ferror-limit=5", "-I" + str(root / "include"), "-Xclang", "-ast-dump=json",
           "-fsyntax-only", str(path)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        return None
    return json.loads(r.stdout)


def strip(n):
    """The expression under casts and parentheses."""
    while n.get("kind") in CASTS and n.get("inner"):
        n = n["inner"][-1]
    return n


def ref(n):
    """(decl kind, name) when n is a plain reference."""
    n = strip(n)
    if n.get("kind") == "DeclRefExpr":
        d = n.get("referencedDecl", {})
        return d.get("kind"), d.get("name")
    return None, None


def path_of(n) -> str:
    """Expression text for a chain of members, elements and dereferences
    over a reference or a call; "" when it is anything else."""
    n = strip(n)
    k = n.get("kind")
    inner = n.get("inner", [])
    if k == "DeclRefExpr":
        return n.get("referencedDecl", {}).get("name") or ""
    if k == "MemberExpr" and inner:
        base = path_of(inner[0])
        return base + ("->" if n.get("isArrow") else ".") + n.get("name", "") if base else ""
    if k == "ArraySubscriptExpr" and len(inner) == 2:
        base, idx = path_of(inner[0]), strip(inner[1])
        if not base:
            return ""
        if idx.get("kind") == "IntegerLiteral":
            return f"{base}[{idx.get('value')}]"
        return f"{base}[{path_of(idx) or '?'}]"
    if k == "UnaryOperator" and inner and n.get("opcode") in ("*", "&"):
        base = path_of(inner[0])
        return n["opcode"] + base if base else ""
    if k == "CallExpr" and inner:
        _, name = ref(inner[0])
        return name + "()" if name else ""
    return ""


def base_decl(n):
    """(decl kind, name) of the reference a path starts from."""
    n = strip(n)
    while n.get("kind") in ("MemberExpr", "ArraySubscriptExpr", "UnaryOperator") and n.get("inner"):
        n = strip(n["inner"][0])
    if n.get("kind") == "CallExpr" and n.get("inner"):
        return "CallExpr", ref(n["inner"][0])[1]
    return ref(n)


def describe(n) -> str:
    """One call argument."""
    n = strip(n)
    k = n.get("kind")
    if k == "IntegerLiteral":
        return "int:" + str(n.get("value"))
    if k == "UnaryOperator" and n.get("opcode") == "-" and n.get("inner"):
        v = strip(n["inner"][0])
        if v.get("kind") == "IntegerLiteral":
            return "int:-" + str(v.get("value"))
    if k == "UnaryOperator" and n.get("opcode") == "&" and n.get("inner"):
        dk, name = ref(n["inner"][0])
        if dk == "FunctionDecl":
            return "addr:" + (name or "?")
    dk, name = ref(n)
    name = name or "?"
    if dk == "ParmVarDecl":
        return "param:" + name
    if dk == "FunctionDecl":
        return "addr:" + name
    if dk == "VarDecl":
        return "sym:" + name
    if k == "CallExpr" and n.get("inner"):
        _, name = ref(n["inner"][0])
        return "call:" + (name or "?")
    p = path_of(n)
    return "field:" + p if p else "expr"


class Extractor:
    def __init__(self, fn):
        self.locals = set()
        self.calls, self.passed = [], []
        self.reads, self.writes = [], []
        self.fn = fn
        body = next((c for c in fn.get("inner", []) if c.get("kind") == "CompoundStmt"), None)
        self.body = body
        if body is not None:
            self.walk(body, [])

    def is_global(self, n) -> str:
        dk, name = base_decl(n)
        if dk == "VarDecl" and name and name not in self.locals:
            return name
        return ""

    def walk(self, n, parents):
        k = n.get("kind")
        inner = n.get("inner", [])
        if k == "VarDecl":
            self.locals.add(n.get("name"))
        if k == "CallExpr" and inner:
            _, callee = ref(inner[0])
            self.calls.append([callee or "?", [describe(a) for a in inner[1:]]])
        if k in ("BinaryOperator", "CompoundAssignOperator") and len(inner) == 2 \
                and n.get("opcode", "").endswith("=") and n.get("opcode") not in ("==", "!=", "<=", ">="):
            g = self.is_global(inner[0])
            if g and g not in self.writes:
                self.writes.append(g)
        if k == "UnaryOperator" and n.get("opcode") in ("++", "--") and inner:
            g = self.is_global(inner[0])
            if g and g not in self.writes:
                self.writes.append(g)
        if k == "DeclRefExpr":
            d = n.get("referencedDecl", {})
            name = d.get("name")
            if d.get("kind") == "VarDecl" and name not in self.locals and name not in self.reads:
                self.reads.append(name)
            if d.get("kind") == "FunctionDecl":
                self.function_ref(n, name, parents)
        for c in inner:
            self.walk(c, parents + [n])

    def function_ref(self, n, name, parents):
        """Record where a function's address goes unless n is a callee."""
        child, how = n, "other"
        for p in reversed(parents):
            pk = p.get("kind")
            if pk in CASTS or (pk == "UnaryOperator" and p.get("opcode") == "&"):
                child = p
                continue
            inner = p.get("inner", [])
            if pk == "CallExpr":
                if inner and inner[0] is child:
                    return
                _, callee = ref(inner[0]) if inner else (None, None)
                how = f"arg:{callee or '?'}:{[i for i, a in enumerate(inner[1:]) if a is child][0]}"
            elif pk == "BinaryOperator" and p.get("opcode") == "=" and len(inner) == 2 and inner[1] is child:
                how = "store:" + (path_of(inner[0]) or "?")
            elif pk == "ReturnStmt":
                how = "return"
            elif pk == "VarDecl":
                how = "store:" + p.get("name", "?")
            break
        self.passed.append([name, how])

    def shape(self) -> tuple[str, str]:
        if self.body is None:
            return "other", ""
        stmts = [c for c in self.body.get("inner", []) if c.get("kind") != "NullStmt"]
        if not stmts:
            return "stub", ""
        if len(stmts) > 1:
            return "other", ""
        s = stmts[0]
        returned = s.get("kind") == "ReturnStmt"
        if returned:
            if not s.get("inner"):
                return "stub", ""
            s = s["inner"][0]
        e = strip(s)
        k = e.get("kind")
        if k == "IntegerLiteral" and returned:
            return "const", str(e.get("value"))
        if k == "CallExpr":
            callee, args = self.calls[0] if len(self.calls) == 1 else ("", [])
            if callee and callee != "?" and all(a.startswith(("param:", "int:")) for a in args):
                params = ["param:" + p.get("name", "") for p in self.fn.get("inner", [])
                          if p.get("kind") == "ParmVarDecl"]
                kind = "thunk" if args == params else "forward"
                return kind, f"{callee}({', '.join(a.split(':', 1)[1] for a in args)})"
            return "other", ""
        if returned:
            p = path_of(e)
            if p and not self.calls:
                dk, _ = base_decl(e)
                if dk in ("VarDecl", "ParmVarDecl") and p not in self.locals:
                    return "getter", p
            if p and len(self.calls) == 1 and base_decl(e)[0] == "CallExpr":
                return "callget", p
            return "other", ""
        if k == "BinaryOperator" and e.get("opcode") == "=" and not self.calls:
            lhs, rhs = e["inner"]
            p, v = path_of(lhs), describe(rhs)
            if p and v.startswith(("param:", "int:")) and base_decl(lhs)[0] in ("VarDecl", "ParmVarDecl"):
                return "setter", f"{p} = {v.split(':', 1)[1]}"
        return "other", ""


def extract(path: Path, root: Path = ROOT):
    """The fact dict of the function a source defines, or None."""
    tree = clang_tree(path, root)
    if tree is None:
        return None
    name = path.name.split(".")[0]
    fn = None
    for n in tree.get("inner", []):
        if n.get("kind") == "FunctionDecl" and any(c.get("kind") == "CompoundStmt" for c in n.get("inner", [])):
            if n.get("name") == name or fn is None:
                fn = n
    if fn is None:
        return None
    x = Extractor(fn)
    shape, detail = x.shape()
    params = [[p.get("name", ""), p.get("type", {}).get("qualType", "")]
              for p in fn.get("inner", []) if p.get("kind") == "ParmVarDecl"]
    return {"name": fn.get("name"), "ret": fn.get("type", {}).get("qualType", "").split("(")[0].strip(),
            "params": params, "shape": shape, "detail": detail, "calls": x.calls, "passed": x.passed,
            "reads": x.reads, "writes": x.writes}


def sources(root: Path = ROOT) -> list[Path]:
    return sorted(p for p in (root / "src").glob("*/*.c"))


def load(root: Path = ROOT, jobs: int = 0, quiet: bool = True) -> dict:
    """{function name: facts}, parsing only the sources that changed."""
    cache_path = CACHE if root == ROOT else root / "build" / "research" / "names" / "facts.json"
    paths = sources(root)
    cache = {}
    if cache_path.exists():
        try:
            data = json.loads(cache_path.read_text())
            if data.get("version") == VERSION:
                cache = data["files"]
        except (ValueError, KeyError):
            cache = {}
    files, todo = {}, []
    for p in paths:
        key = p.name + ":" + hashlib.sha1(p.read_bytes()).hexdigest()
        if key in cache:
            files[key] = cache[key]
        else:
            todo.append((p, key))
    if todo:
        if not os.path.exists(CLANG):
            sys.exit(f"namefacts: {CLANG} is needed to read the sources")
        if not quiet:
            print(f"namefacts: parsing {len(todo)} sources", file=sys.stderr)
        with concurrent.futures.ThreadPoolExecutor(jobs or min(8, os.cpu_count() or 2)) as pool:
            for (p, key), fact in zip(todo, pool.map(lambda t: extract(t[0], root), todo)):
                files[key] = fact
        cache_path.parent.mkdir(parents=True, exist_ok=True)
        tmp = cache_path.with_suffix(".tmp%d" % os.getpid())
        # Entries of other worktrees' versions of a file stay: they share the cache.
        cache.update(files)
        tmp.write_text(json.dumps({"version": VERSION, "files": cache}))
        os.replace(tmp, cache_path)
    out = {}
    for key, fact in files.items():
        if fact:
            out[key.split(":")[0].split(".")[0]] = fact
    return out


def main(argv: list[str]) -> int:
    if argv and argv[0] == "build":
        jobs = int(argv[argv.index("-j") + 1]) if "-j" in argv else 0
        facts = load(jobs=jobs, quiet=False)
        shapes = {}
        for f in facts.values():
            shapes[f["shape"]] = shapes.get(f["shape"], 0) + 1
        print(f"{len(facts)} functions: " + ", ".join(f"{k} {v}" for k, v in sorted(shapes.items())))
        return 0
    if len(argv) == 2 and argv[0] == "show":
        fact = load().get(argv[1])
        if fact is None:
            print(f"no C source facts for {argv[1]}", file=sys.stderr)
            return 1
        print(json.dumps(fact, indent=1))
        return 0
    print(__doc__, file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
