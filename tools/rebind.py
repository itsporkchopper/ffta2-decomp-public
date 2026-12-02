#!/usr/bin/env python3
"""Rename parameters, locals, file-scope statics, fields, private types and
macros inside source files, and prove that only the names changed.

    rebind.py decls FUNC            the bindings of FUNC's file, one per line,
                                    in the scope spelling a map uses
    rebind.py check MAP [options]   plan and verify every row, write nothing
                                    in src/ (proposed files: build/rebind/,
                                    or $REBIND_TMP for parallel runs)
    rebind.py apply MAP [options]   check, then rewrite the files; refuses when
                                    any file fails (--skip-bad: apply the rest)
    options: --no-compile  skip the match.py check (apply refuses with it)
             --root DIR    the checkout to read and write (default: this one)

Linker-visible functions and globals are renamed with rename.py.

MAP is tab-separated: function_symbol, scope, old, new, then anything
(evidence). A header row and `#` comments are skipped. The file edited is
the function's own source. Scopes:
    param[:OWNER]            a parameter of OWNER (default: the row's function)
    local[:OWNER][:lineN]    a local variable; every selected local of that
                             name in OWNER unless lineN gives its declaration
                             line. The default declarations take priority.
    static                   a file-scope static variable, including its
                             redeclarations spelled in the same file
    field:TYPE.OLD           a field of struct/union TYPE (tag or typedef
                             name; nested unnamed records belong to TYPE);
                             field:TYPE means the same, and TYPE
                             `anonymous` is a record with no name at all
    field:global:VAR.OLD     a field of the record type of global VAR, for
                             a global declared with an unnamed struct
                             append :lineN to either OLD-qualified field
                             scope to select one declaration on line N
    field                    every field named OLD in the file
    enum                     an enumeration constant
    type                     a typedef, struct, union or enum tag of the file
    macro                    an object or function macro defined in the file
`parameter` and `typedef` are accepted for param and type, and a bare
TYPE.OLD for a field, as the earlier maps wrote them; a function_symbol
that has since been renamed is followed through tools/renames.txt.
Anything else is reported as unsupported.

How a file is checked, in order; all of it is exact:
1. clang parses the default and, where used, BUGFIX profiles. Param, local,
   static, field and enum rows are resolved
   to declarations, and each use is found through the declaration it
   refers to, so a same-named binding elsewhere is left alone. A use that
   is spelled inside a macro body outside the file, or a token-pasted one,
   fails the row. type and macro rows rename every such word in the file
   and are refused when a variable, field or constant has that name.
2. Tokens: the old and new files have the same tokens, comments and
   spacing except identifiers changed OLD -> NEW by a row of this file.
3. NEW is not a keyword, a types.h name, a symbol or a macro of the file.
   It may repeat another word of the file (two structs with a field x):
   check 4, which sees macros expanded, decides whether that captured
   anything.
4. The two clang ASTs are equal up to the renames: same shape, and every
   use refers to the declaration at the same position. A rename that
   captured or shadowed another binding changes this.
5. Compile the proposed file once per compiler and instruction mode.
   `match.py check` verifies every function in the resulting object. For
   BUGFIX inputs, compile both guarded versions and compare linked content.

Not covered: assembly sources, macro parameters, a file clang cannot
parse (reported; fix the map or edit by hand and use match.py check), and
names in other files: the structs here are private per-file copies, so a
field renamed in one file keeps its old name in the others.
"""
from __future__ import annotations
import contextlib
import functools
import io
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

CLANG = "/usr/bin/clang"
TOKEN = re.compile(r"""/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|"""
                   r"""[A-Za-z_][A-Za-z0-9_]*|\.?[0-9](?:[eEpP][+-]|[A-Za-z0-9_.])*|\s+|.""", re.S)
IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
WORD = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
HEXID = re.compile(r"^0x[0-9a-f]+$")
BUGFIX = "-DBUGFIX=1"
BUGFIX_WORD = re.compile(r"\bBUGFIX\b")
INCLUDE_TRACE = re.compile(r"^\.+ (.+)$", re.M)
KEYWORDS = set("""auto break case char const continue default do double else enum
extern float for goto if inline int long register return short signed sizeof
static struct switch typedef union unsigned void volatile while asm
u8 u16 u32 u64 s8 s16 s32 s64 vu8 vu16 vu32 BOOL fx32 fx16 TRUE FALSE NULL""".split())
ID_KEYS = {"id", "referencedMemberDecl", "previousDecl", "parentDeclContextId"}
VAR_KINDS = {"ParmVarDecl", "VarDecl", "FieldDecl", "EnumConstantDecl"}
TYPE_KINDS = {"TypedefDecl", "RecordDecl", "EnumDecl"}


class Problem(Exception):
    pass


class Row:
    def __init__(self, func, scope, old, new, lineno):
        self.func, self.scope, self.old, self.new, self.lineno = func, scope, old, new, lineno
        self.kind, self.owner, self.line, self.record = parse_scope(scope, func, old)

    def __str__(self):
        return f"{self.func} {self.scope} {self.old} -> {self.new}"


def parse_scope(scope: str, func: str, old: str):
    """(kind, owner function, declaration line, record) or kind None."""
    parts = scope.split(":")
    if len(parts) == 1 and "." in scope:       # the earliest maps wrote T.f
        parts = ["field", scope]
    kind = {"parameter": "param", "typedef": "type"}.get(parts[0], parts[0])
    rest = parts[1:]
    if kind in ("param", "local"):
        owner, line = func, None
        for p in rest:
            m = re.match(r"^line(\d+)$", p)
            if m:
                line = int(m.group(1))
            elif IDENT.match(p):
                owner = p
            else:
                return None, None, None, None
        return kind, owner, line, None
    if kind == "field":
        if not rest:
            return kind, None, None, None
        line = None
        if len(rest) > 1 and "." in rest[-2]:
            position = re.fullmatch(r"line([1-9][0-9]*)", rest[-1])
            if position:
                line = int(position.group(1))
                rest = rest[:-1]
        if rest[0] == "global" and len(rest) == 2:      # the record type of a global
            m = re.match(r"^([A-Za-z_][A-Za-z0-9_]*)\.([A-Za-z_][A-Za-z0-9_]*)$", rest[1])
            if m and m.group(2) == old:
                return kind, m.group(1), line, None
            return None, None, None, None
        m = re.match(r"^([A-Za-z_][A-Za-z0-9_]*)(?:\.([A-Za-z_][A-Za-z0-9_]*))?$", rest[0])
        if len(rest) == 1 and m and m.group(2) in (None, old):
            return kind, None, line, m.group(1)
        return None, None, None, None
    if kind in ("static", "enum", "type", "macro") and (kind == "type" or not rest):
        return kind, None, None, None
    return None, None, None, None


def read_map(path: Path) -> list[Row]:
    rows = []
    for n, line in enumerate(path.read_text().splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        cols = [c.strip() for c in line.split("\t")]
        if cols[0] == "function_symbol":
            continue
        if len(cols) < 4:
            raise Problem(f"{path}:{n}: need function_symbol, scope, old, new")
        rows.append(Row(cols[0], cols[1], cols[2], cols[3], n))
    return rows


# ------------------------------------------------------------------ clang

def clang_ast(path: Path, root: Path, guarded: bool = False, includes: list[Path] | None = None):
    cmd = [CLANG, "-x", "c", "-target", "armv5te-none-eabi", "-fno-builtin", "-Wno-everything",
           "-ferror-limit=5", "-I" + str(root / "include"), "-Xclang", "-ast-dump=json",
           "-fsyntax-only", str(path)]
    if guarded:
        cmd.insert(1, BUGFIX)
    if includes is not None:
        cmd.insert(1, "-H")
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        first = next((ln for ln in r.stderr.splitlines() if "error:" in ln), r.stderr.strip()[:200])
        profile = " (BUGFIX)" if guarded else ""
        raise Problem(f"clang cannot parse {path.name}{profile}: {first}")
    tree = json.loads(r.stdout)
    _stamp_files(tree, [None])
    if includes is not None:
        includes.extend(Path(header).absolute() for header in INCLUDE_TRACE.findall(r.stderr))
    return tree


def _stamp_files(node, cur):
    """clang prints a location's file only when it differs from the one
    printed before; walk in print order and put it on every location."""
    if isinstance(node, dict):
        if "offset" in node:
            if "file" in node:
                cur[0] = node["file"]
            node["_file"] = cur[0]
        for v in node.values():
            if isinstance(v, (dict, list)):
                _stamp_files(v, cur)
    elif isinstance(node, list):
        for v in node:
            _stamp_files(v, cur)


class FileModel:
    """Declarations and uses of one source file."""

    def __init__(self, path: Path, text: str, root: Path, guarded: bool = False):
        self.path, self.text = path, text
        self.guarded = guarded
        self.includes = []
        self.tree = clang_ast(path, root, guarded, self.includes if not guarded else None)
        self.decls = []          # dicts: id kind name offset line function records type
        self.uses = {}           # declaration id -> [location dict]
        self.previous_vars = {}  # variable declaration id -> previous declaration id
        self.typedef_of = {}     # record id -> typedef name
        self.globals = {}        # global variable -> (type words, unnamed record id)
        self.macros = set(re.findall(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)", text, re.M))
        self._collect_typedefs(self.tree)
        self._walk(self.tree, None, [])

    def _collect_typedefs(self, node):
        for n in _nodes(node):
            if n.get("kind") == "TypedefDecl" and n.get("name"):
                for sub in _nodes(n):
                    d = sub.get("decl") or sub.get("ownedTagDecl")
                    if isinstance(d, dict) and d.get("kind") in ("RecordDecl", "EnumDecl"):
                        self.typedef_of.setdefault(d["id"], n["name"])

    def own_offset(self, loc, word):
        """Offset of `word` in this file for a clang location, or None."""
        cands = [loc.get("spellingLoc"), loc.get("expansionLoc")] if "spellingLoc" in loc else [loc]
        for c in cands:
            if not c or "offset" not in c or c.get("_file") != str(self.path):
                continue
            o = c["offset"]
            if self.text.startswith(word, o) and not _wordchar(self.text, o - 1) \
                    and not _wordchar(self.text, o + len(word)):
                return o
        return None

    def _walk(self, n, function, records):
        kind = n.get("kind")
        if kind == "FunctionDecl":
            function = n.get("name")
        if kind == "RecordDecl":
            records = records + [n]
        if kind == "VarDecl":
            self.previous_vars[n["id"]] = n.get("previousDecl")
        if kind in VAR_KINDS | TYPE_KINDS and n.get("name"):
            location = n.get("loc", {})
            off = self.own_offset(location, n["name"])
            if off is not None:
                names = []
                for r in records[:-1] if kind == "RecordDecl" else records:
                    names += [x for x in (r.get("name"), self.typedef_of.get(r["id"])) if x]
                self.decls.append(dict(id=n["id"], kind=kind, name=n["name"], offset=off,
                                       expansion=location.get("expansionLoc", {}).get("offset"),
                                       line=self.text.count("\n", 0, off) + 1, function=function,
                                       records=names, record_ids=[r["id"] for r in records],
                                       storage=n.get("storageClass"),
                                       type=(n.get("type") or {}).get("qualType", "")))
        ref = n.get("referencedDecl")
        if isinstance(ref, dict) and "id" in ref:
            self.uses.setdefault(ref["id"], []).append((n.get("range", {}).get("begin", {}), n))
        if "referencedMemberDecl" in n:
            self.uses.setdefault(n["referencedMemberDecl"], []).append((n.get("range", {}).get("end", {}), n))
        prev = None
        for c in n.get("inner", []):
            if kind == "TranslationUnitDecl" and c.get("kind") == "VarDecl" and c.get("name"):
                qual = (c.get("type") or {}).get("qualType", "")
                unnamed = prev["id"] if "unnamed" in qual and prev and prev.get("kind") == "RecordDecl" else None
                self.globals[c["name"]] = (set(WORD.findall(re.sub(r"\(unnamed[^)]*\)", "", qual))), unnamed)
            self._walk(c, function, records)
            prev = c

    def named(self, name):
        return [d for d in self.decls if d["name"] == name]

    def bindings_at(self, edits):
        """All declaration IDs using the edited token spellings in this AST."""
        names = {old for old, _ in edits.values()}
        bindings = {}

        def add(location, name, decl_id):
            if name not in names:
                return
            offset = self.own_offset(location, name)
            if offset in edits:
                bindings.setdefault(offset, set()).add(decl_id)

        nodes = list(_nodes(self.tree))
        labels = {n["declId"]: n["name"] for n in nodes if n.get("kind") == "LabelStmt"}
        for node in nodes:
            kind = node.get("kind", "")
            if kind.endswith("Decl") and "loc" in node:
                add(node["loc"], node.get("name"), node["id"])
            elif kind == "LabelStmt":
                add(node["range"]["begin"], node["name"], node["declId"])
            elif kind in ("GotoStmt", "AddrLabelExpr"):
                target = node.get("targetLabelDeclId") or node.get("labelDeclId")
                add(node["range"]["end"], labels.get(target), target)
        for decl_id, uses in self.uses.items():
            for location, node in uses:
                reference = node.get("referencedDecl") or node
                add(location, reference.get("name"), decl_id)
        return bindings

    def first_var_decl(self, decl_id):
        while self.previous_vars.get(decl_id):
            decl_id = self.previous_vars[decl_id]
        return decl_id

    def scope_of(self, d) -> str:
        if d["kind"] == "ParmVarDecl":
            return f"param:{d['function']}"
        if d["kind"] == "VarDecl":
            if d["function"]:
                return f"local:{d['function']}:line{d['line']}"
            return "static" if d["storage"] == "static" else "global"
        if d["kind"] == "FieldDecl":
            fields = [candidate for candidate in self.named(d["name"]) if candidate["kind"] == "FieldDecl"]
            if not d["records"] and len(fields) == 1:
                return "field"
            record = d["records"][0] if d["records"] else "anonymous"
            scope = f"field:{record}.{d['name']}"
            if sum(field_in_record(candidate, record) for candidate in fields) > 1:
                scope += f":line{d['line']}"
            return scope
        if d["kind"] == "EnumConstantDecl":
            return "enum"
        return "type"


def _nodes(node):
    stack = [node]
    while stack:
        n = stack.pop()
        if isinstance(n, dict):
            yield n
            stack.extend(n.values())
        elif isinstance(n, list):
            stack.extend(n)


def _wordchar(text: str, i: int) -> bool:
    return 0 <= i < len(text) and (text[i].isalnum() or text[i] == "_")


def field_in_record(decl, record):
    return record in decl["records"] or record == "anonymous" and not decl["records"]


# ------------------------------------------------------------------ planning

def select_decls(model: FileModel, row: Row):
    want = {"param": "ParmVarDecl", "local": "VarDecl", "static": "VarDecl",
            "field": "FieldDecl", "enum": "EnumConstantDecl"}[row.kind]
    targets = [d for d in model.named(row.old) if d["kind"] == want]
    if row.kind in ("param", "local"):
        targets = [d for d in targets if d["function"] in (row.owner, current_name(row.owner))]
    if row.kind == "static":
        roots = {model.first_var_decl(d["id"]) for d in targets if model.scope_of(d) == "static"}
        declarations = {decl_id for decl_id in model.previous_vars if model.first_var_decl(decl_id) in roots}
        targets = [d for d in targets if d["id"] in declarations]
        if len(targets) != len(declarations):
            raise Problem(f"{row}: a declaration is not spelled in this file")
    owner = row.owner
    if row.kind == "field" and row.record:
        fields = targets
        targets = [d for d in fields if field_in_record(d, row.record)]
        if not targets and (row.record in model.globals or current_name(row.record) in model.globals):
            targets, owner = fields, row.record      # field:VAR.OLD, VAR a global
    if row.kind == "field" and owner:
        words, unnamed = model.globals.get(owner) or model.globals.get(current_name(owner)) or (set(), None)
        targets = [d for d in targets if words & set(d["records"]) or unnamed in d["record_ids"]]
    if row.line is not None:
        targets = [d for d in targets if d["line"] == row.line]
        if row.kind == "field" and len(targets) > 1:
            raise Problem(f"{row}: more than one field is declared on line {row.line}")
    return targets


def plan_file(model: FileModel, rows: list[Row],
              guarded: FileModel | None = None) -> tuple[dict[int, tuple[str, str]], list[str]]:
    """offset -> (old, new) for every token to change, and row errors."""
    models = (model, guarded) if guarded is not None else (model,)
    allowed = [{} for _ in models]
    scoped_pairs = set()
    edits, errors = {}, []

    def put(off, row):
        prev = edits.get(off)
        if prev and prev != (row.old, row.new):
            errors.append(f"{row}: the token at offset {off} is also renamed to {prev[1]}")
        edits[off] = (row.old, row.new)

    for row in rows:
        if row.kind is None:
            errors.append(f"{row}: unsupported scope")
            continue
        if not IDENT.match(row.new) or row.old == row.new:
            errors.append(f"{row}: NEW is not a usable name")
            continue
        if row.kind in ("type", "macro"):
            named = [d for profile in models for d in profile.named(row.old)]
            other = [d for d in named if d["kind"] in VAR_KINDS]
            is_type = any(d["kind"] in TYPE_KINDS for d in named)
            if row.kind == "type" and not is_type or row.kind == "macro" and row.old not in model.macros:
                errors.append(f"{row}: no {row.kind} of that name is declared in the file")
            elif other or (row.kind == "macro" and is_type) or (row.kind == "type" and row.old in model.macros):
                errors.append(f"{row}: the file also declares {row.old} as something else; "
                              "rename that first or edit by hand")
            else:
                for m in WORD.finditer(_blank_noncode(model.text)):
                    if m.group() == row.old:
                        put(m.start(), row)
            continue
        try:
            selections = [select_decls(profile, row) for profile in models]
        except Problem as error:
            errors.append(str(error))
            continue
        primary = next((targets for targets in selections if targets), [])
        if not primary:
            have = ", ".join(sorted({profile.scope_of(d) for profile in models
                                    for d in profile.named(row.old)})) or "nothing"
            errors.append(f"{row}: no such binding (the file declares {row.old} as: {have})")
            continue
        anchors = {(d["offset"], d["expansion"]) for d in primary}
        pair = row.old, row.new
        scoped_pairs.add(pair)
        for profile, targets, bindings in zip(models, selections, allowed):
            chosen = [d for d in targets if (d["offset"], d["expansion"]) in anchors]
            if row.kind == "static":
                roots = {profile.first_var_decl(d["id"]) for d in chosen}
                chosen = [d for d in targets if profile.first_var_decl(d["id"]) in roots]
            for d in chosen:
                bindings.setdefault(pair, set()).add(d["id"])
                put(d["offset"], row)
                for loc, _ in profile.uses.get(d["id"], []):
                    off = profile.own_offset(loc, row.old)
                    if off is None:
                        errors.append(f"{row}: a use is not spelled in this file (macro body or pasted token)")
                        break
                    put(off, row)
    if guarded is not None and not errors:
        scoped_edits = {off: pair for off, pair in edits.items() if pair in scoped_pairs}
        for profile, bindings in zip(models, allowed):
            label = "BUGFIX" if profile.guarded else "default"
            for offset, decl_ids in profile.bindings_at(scoped_edits).items():
                pair = scoped_edits[offset]
                if decl_ids - bindings.get(pair, set()):
                    line = model.text.count("\n", 0, offset) + 1
                    errors.append(f"{model.path.name}:{line} ({label}): {pair[0]} also refers to another binding")
    return edits, errors


def _blank_noncode(text: str) -> str:
    """text with comments and string/char literals replaced by spaces."""
    out = []
    for m in TOKEN.finditer(text):
        t = m.group()
        out.append(" " * len(t) if t[0] in "\"'" or t.startswith(("/*", "//")) else t)
    return "".join(out)


def uses_bugfix(text: str) -> bool:
    text = text.replace("\\\r\n", "").replace("\\\n", "")
    return bool(BUGFIX_WORD.search(text) and BUGFIX_WORD.search(_blank_noncode(text)))


def rewrite(text: str, edits: dict[int, tuple[str, str]]) -> str:
    for off in sorted(edits, reverse=True):
        old, new = edits[off]
        assert text.startswith(old, off)
        text = text[:off] + new + text[off + len(old):]
    return text


# ------------------------------------------------------------------ proofs

def token_check(base: str, proposed: str, pairs: set) -> str:
    a, b = TOKEN.findall(base), TOKEN.findall(proposed)
    if len(a) != len(b):
        return "token count changed"
    for x, y in zip(a, b):
        if x != y and not (IDENT.match(x) and IDENT.match(y) and (x, y) in pairs):
            return f"token {x!r} became {y!r}"
    return ""


def canonical(tree) -> list:
    """The AST as a flat list with locations dropped and node ids replaced
    by their order of first appearance."""
    ids, out = {}, []

    def walk(n):
        if isinstance(n, dict):
            for k, v in n.items():
                if k in ("loc", "range", "_file", "mangledName"):
                    continue
                if isinstance(v, (dict, list)):
                    out.append(("{", k))
                    walk(v)
                    out.append(("}", k))
                elif isinstance(v, str) and (k in ID_KEYS or HEXID.match(v)):
                    out.append((k, "#%d" % ids.setdefault(v, len(ids))))
                elif isinstance(v, str):
                    out.append((k, re.sub(r" at [^)]*\)", " at)", v)))
                else:
                    out.append((k, v))
        elif isinstance(n, list):
            for v in n:
                walk(v)
    walk(tree)
    return out


def ast_check(base_tree, new_tree, pairs: set) -> str:
    a, b = canonical(base_tree), canonical(new_tree)
    if len(a) != len(b):
        return "the AST has a different shape"
    for (ka, va), (kb, vb) in zip(a, b):
        if ka != kb:
            return "the AST has a different shape"
        if va == vb:
            continue
        if isinstance(va, str) and isinstance(vb, str) and not va.startswith("#"):
            pa, pb = re.split(r"([A-Za-z_][A-Za-z0-9_]*)", va), re.split(r"([A-Za-z_][A-Za-z0-9_]*)", vb)
            if len(pa) == len(pb) and all(x == y or (x, y) in pairs for x, y in zip(pa, pb)):
                continue
        return f"the AST differs at {ka}: {va!r} became {vb!r}"
    return ""


def name_problems(rows: list[Row], base: str, symbols: set) -> list[str]:
    """NEW may repeat a word of the file (two structs with a field x, a
    macro parameter): the AST check, which sees macros expanded, decides
    whether that captured anything. A macro name of the file is refused."""
    macro_words = set(re.findall(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)", base, re.M))
    out = []
    for row in rows:
        if row.new in KEYWORDS:
            out.append(f"{row}: NEW is a keyword or a types.h name")
        elif row.new == "BUGFIX":
            out.append(f"{row}: NEW is the BUGFIX build macro")
        elif row.new in symbols:
            out.append(f"{row}: NEW is a symbol")
        elif row.new in macro_words and row.kind != "macro":
            out.append(f"{row}: NEW is a macro of the file")
    return out


def compile_mismatches(funcs: list[str], src: Path) -> list[tuple[str, str]]:
    symbols = match.load_symbols()
    mismatches = []
    with tempfile.TemporaryDirectory() as directory:
        compiled = {}
        for func in funcs:
            if func not in symbols:
                mismatches.append((func, f"unknown symbol {func}"))
                continue
            compiler = match.compiler_for(func)
            thumb = symbols[func].mode == "thumb"
            profile = (compiler, thumb)
            if profile not in compiled:
                obj = Path(directory) / f"{len(compiled)}.o"
                ok, diagnostic = match.compile_src(src, obj, compiler, thumb)
                compiled[profile] = (obj if ok else None, diagnostic)
            obj, diagnostic = compiled[profile]
            if obj is None:
                lines = diagnostic.splitlines()
                mismatches.append((func, lines[-1] if lines else "COMPILE ERROR"))
                continue

            buf = io.StringIO()
            try:
                with contextlib.redirect_stdout(buf):
                    ok = match.check(func, src, compiler, quiet=True, obj=obj)
            except SystemExit as error:
                mismatches.append((func, str(error)))
            else:
                if not ok:
                    lines = buf.getvalue().strip().splitlines()
                    mismatches.append((func, lines[-1] if lines else ""))
    return mismatches


def linked_content(path: Path):
    """Runtime sections, public definitions, and relocation referents without debug metadata."""
    data, sections, symbols, relocs = match.read_elf(path)
    allocated = [i for i, section in enumerate(sections) if section["flags"] & 2]
    order = {index: number for number, index in enumerate(allocated)}
    content = []
    for index in allocated:
        section = sections[index]
        name, kind, flags, size, align, offset = (section[key] for key in
                                                  ("name", "type", "flags", "size", "align", "off"))
        raw = data[offset:offset + size] if kind != 8 else b""
        references = []
        for off, reloc, target, addend in relocs.get(index, []):
            target_section = target["shndx"]
            address = ("section", order[target_section]) if target_section in order else ("special", target_section)
            # An allocated local symbol is identified by its section and value.
            # Preserve public and undefined names used for linkage.
            label = target["name"] if target["bind"] or target_section not in order else ""
            references.append((off, reloc, address, target["value"], label, addend))
        content.append((name, kind, flags, size, align, raw, tuple(references)))
    public = sorted((sym["name"], sym["bind"], sym["type"], sym["value"], sym["size"],
                     order.get(sym["shndx"], sym["shndx"]))
                    for sym in symbols if sym["bind"] and
                    (sym["shndx"] in order or sym["shndx"] in (0xfff1, 0xfff2)))
    return content, public


def guarded_compile_mismatch(funcs: list[str], base: Path, proposed: Path) -> str:
    symbols = match.load_symbols()
    profiles = dict.fromkeys((match.compiler_for(func), symbols[func].mode == "thumb") for func in funcs)
    with tempfile.TemporaryDirectory() as directory:
        original_obj = Path(directory) / "original.o"
        proposed_obj = Path(directory) / "proposed.o"
        for compiler, thumb in profiles:
            profile = f"BUGFIX {compiler} {'thumb' if thumb else 'arm'}"
            for src, obj in ((base, original_obj), (proposed, proposed_obj)):
                ok, diagnostic = match.compile_src(src, obj, compiler, thumb, extra=(BUGFIX,))
                if not ok:
                    lines = diagnostic.splitlines()
                    version = "original" if src == base else "proposed"
                    return f"{profile} {version} compile failed ({lines[-1] if lines else 'no diagnostic'})"
            if linked_content(original_obj) != linked_content(proposed_obj):
                return f"{profile} linked object content differs"
    return ""


_RENAMES = None


def current_name(func: str) -> str:
    """A function's present name, following tools/renames.txt."""
    global _RENAMES
    if _RENAMES is None:
        renames = match.ROOT / "tools" / "renames.txt"
        _RENAMES = dict(ln.split() for ln in renames.read_text().splitlines() if len(ln.split()) == 2) \
            if renames.exists() else {}
    fwd, hops = _RENAMES, 0
    while func in fwd and hops < 20:
        func, hops = fwd[func], hops + 1
    return func


def source_for(func: str, root: Path):
    syms = match.load_symbols()
    if func not in syms:
        func = current_name(func)
    if func not in syms:
        raise Problem(f"{func} is not a symbol")
    p = match.source_path(syms[func])
    p = root / p.relative_to(match.ROOT)
    if not p.exists() or p.suffix != ".c":
        raise Problem(f"{func}: no C source ({p.name})")
    return p


def process(rows: list[Row], root: Path, compile_: bool):
    """-> [(path, proposed text, errors, edits count)] per source file."""
    symbols = set(match.load_symbols())
    by_file, results = {}, []
    for row in rows:
        try:
            by_file.setdefault(source_for(row.func, root), []).append(row)
        except Problem as e:
            results.append((None, None, [f"{row}: {e}"], 0))
    out_dir = Path(os.environ.get("REBIND_TMP") or match.ROOT / "build" / "rebind")
    grouped = match.grouped_c_sources() if compile_ else {}

    @functools.lru_cache(maxsize=None)
    def guarded_header(header: Path) -> bool:
        if not header.is_relative_to(root):
            return False
        try:
            return uses_bugfix(header.read_text())
        except OSError:
            # The default AST included it, so verify both profiles if it disappeared.
            return True

    for path, frows in by_file.items():
        base = path.read_text()
        errors, proposed, edits = [], None, {}
        try:
            model = FileModel(path, base, root)
            has_guard = uses_bugfix(base) or any(guarded_header(header) for header in model.includes)
            guarded = FileModel(path, base, root, guarded=True) if has_guard else None
            edits, errors = plan_file(model, frows, guarded)
            errors += name_problems(frows, base, symbols)
            if not errors:
                proposed = rewrite(base, edits)
                pairs = {(r.old, r.new) for r in frows}
                why = token_check(base, proposed, pairs)
                if why:
                    errors.append(f"{path.name}: {why}")
            if not errors:
                tmp = out_dir / path.parent.name / path.name
                tmp.parent.mkdir(parents=True, exist_ok=True)
                tmp.write_text(proposed)
                profiles = (model, guarded) if guarded is not None else (model,)
                for profile in profiles:
                    why = ast_check(profile.tree, clang_ast(tmp, root, profile.guarded), pairs)
                    if why:
                        label = " (BUGFIX)" if profile.guarded else ""
                        errors.append(f"{path.name}{label}: {why}")
                if not errors and compile_:
                    funcs = grouped.get(path.relative_to(root).as_posix(), [current_name(frows[0].func)])
                    for func, diagnostic in compile_mismatches(funcs, tmp):
                        errors.append(f"{path.name}: match.py check {func} does not print MATCH ({diagnostic})")
                    if not errors and guarded is not None:
                        why = guarded_compile_mismatch(funcs, path, tmp)
                        if why:
                            errors.append(f"{path.name}: {why}")
        except Problem as e:
            errors.append(str(e))
        results.append((path, proposed, errors, len(edits)))
    return results


# ------------------------------------------------------------------ commands

def cmd_decls(func: str, root: Path) -> int:
    path = source_for(func, root)
    model = FileModel(path, path.read_text(), root)
    print(f"# {path.relative_to(root)}: function_symbol, scope, old, type")
    file_statics = set()
    siblings = set(match.grouped_c_sources().get(path.relative_to(root).as_posix(), [])) - {current_name(func)}
    for d in sorted(model.decls, key=lambda d: d["offset"]):
        if d["function"] in siblings:
            continue
        scope = model.scope_of(d)
        if scope == "global" or (scope == "static" and d["name"] in file_statics):
            continue
        if scope == "static":
            file_statics.add(d["name"])
        print(f"{func}\t{scope}\t{d['name']}\t{d['type']}")
    for m in sorted(model.macros):
        print(f"{func}\tmacro\t{m}\t")
    return 0


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    root = match.ROOT
    if "--root" in argv:
        root = Path(argv[argv.index("--root") + 1]).resolve()
        args.remove(argv[argv.index("--root") + 1])
    try:
        if len(args) == 2 and args[0] == "decls":
            return cmd_decls(args[1], root)
        if len(args) != 2 or args[0] not in ("check", "apply"):
            print(__doc__, file=sys.stderr)
            return 2
        compile_ = "--no-compile" not in argv
        if args[0] == "apply" and not compile_:
            raise Problem("apply needs the compile check")
        rows = read_map(Path(args[1]))
        results = process(rows, root, compile_)
    except Problem as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    bad = [r for r in results if r[2]]
    good = [r for r in results if not r[2]]
    for _, _, errors, _ in bad:
        for e in errors:
            print("error: " + e)
    tokens = sum(r[3] for r in good)
    proof = "tokens, AST" + (", MATCH" if compile_ else "; NOT compiled")
    print(f"{len(rows)} rows, {len(good) + len(bad)} files: {len(good)} pass ({proof}; "
          f"{tokens} tokens to change), {len(bad)} fail")
    if args[0] == "apply":
        if bad and "--skip-bad" not in argv:
            print("nothing written (--skip-bad applies the files that pass)")
            return 1
        for path, proposed, _, _ in good:
            path.write_text(proposed)
        print(f"rewrote {len(good)} files under {root}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
