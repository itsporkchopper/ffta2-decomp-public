"""Native parity gates for the p5+RW-guard allocation observer.

This observer supplies bounded diagnostics, never matching authority. No
guarded binary, trace, or attestation is reused between runs.
"""
import hashlib
import json
import re
import os
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path

P5 = "2.0/sp1p5"
P6 = "2.0/sp1p6"
PROFILE = "p5-rwguard-for-sp6"
STOCK_HASHES = {
    P5: "89b2fc16c7f1f29ede1e52bdee5bc8ae4d63fe7e50d8074354dfd92c43d47aca",
    P6: "2819dea7ae847ff83699d18bbc567238abe2804b6783b3bcc5893c5e546b0334",
}
GUARD_OFFSET = 0x109B34
GUARD_OLD = bytes.fromhex("0fb74602a9020000007411")
GUARD_NEW = bytes.fromhex("0fb7460224033c02751290")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def supported(version):
    return version in (P5, P6)


def check_stock(path, version):
    if digest(Path(path).read_bytes()) != STOCK_HASHES[version]:
        raise ValueError("xray: unsupported stock compiler hash: " + version)


def apply_rw_guard(image, hook_ranges):
    """Apply only to pinned pristine p5, with disjoint half-open hook ranges."""
    if image[GUARD_OFFSET:GUARD_OFFSET + len(GUARD_OLD)] != GUARD_OLD:
        raise ValueError("xray: unexpected RW guard window")
    if digest(image) != STOCK_HASHES[P5]:
        raise ValueError("xray: unsupported stock compiler hash")
    end = GUARD_OFFSET + len(GUARD_OLD)
    if any(start < end and stop > GUARD_OFFSET for start, stop in hook_ranges):
        raise ValueError("xray: RW guard overlaps an observer hook")
    return image[:GUARD_OFFSET] + GUARD_NEW + image[end:]


def input_identity(source, includes, flags, executables, environment):
    """Bind literal include closure and runtime inputs; refuse unknown includes.

    Even conditional includes are resolved. Conservative refusal is preferable
    to attesting an incomplete dependency set. Environment values stay private.
    """
    includes = [Path(os.path.abspath(p)) for p in includes]
    files = {}

    def visit(path):
        path = Path(os.path.abspath(path))
        if str(path) in files:
            return
        data = path.read_bytes()
        files[str(path)] = dict(resolved=str(path.resolve()), sha256=digest(data))
        text = data.decode("utf-8")
        # MWCC can enable trigraph translation with an in-source pragma.
        # Refuse before lexical scanning rather than miss a hidden directive.
        if re.search(r"\?\?[=/\x27()!<>-]", text):
            raise ValueError("xray: unsupported trigraph preprocessing in " + str(path))
        text = re.sub(r"\\\r?\n", "", text)
        tokens = r'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|/\*.*?\*/|//[^\n]*'''
        text = re.sub(tokens, lambda m: " " + "\n" * m.group().count("\n")
                      if m.group().startswith(("/*", "//")) else m.group(), text, flags=re.S)
        for match in re.finditer(r"^\s*#\s*(?:include|include_next|import)\b([^\n]*)", text, re.M):
            arg = match.group(1).strip()
            literal = re.fullmatch(r'"([^"\n]+)"|<([^>\n]+)>', arg)
            if not literal or "include_next" in match.group(0):
                raise ValueError("xray: unsupported computed include in " + str(path))
            name = literal.group(1) or literal.group(2)
            dirs = ([path.parent] if literal.group(1) else []) + includes
            found = next((d / name for d in dirs if (d / name).is_file()), None)
            if found is None:
                raise ValueError("xray: unresolved include " + name)
            visit(found)

    visit(source)
    runtime = {str(Path(p).resolve()): digest(Path(p).read_bytes()) for p in executables}
    return dict(source=os.path.abspath(source), files=files, includes=list(map(str, includes)),
                flags=list(flags), runtime=runtime,
                environment=digest(json.dumps(dict(environment), sort_keys=True).encode()))


def native_signature(path, func):
    """Canonical allocated payload/relocations, plus checked function bounds.

    Debug/timestamp sections do not affect this signature. Comparing every
    allocated section also covers data referenced by an otherwise equal caller.
    """
    from match import BRANCH_RELOCS, read_elf
    try:
        raw = Path(path).read_bytes()
        if len(raw) < 52 or raw[:7] != b"\x7fELF\x01\x01\x01":
            raise ValueError("not a little-endian ELF32 object")
        if struct.unpack_from("<HH", raw, 16) != (1, 40):
            raise ValueError("not an ARM relocatable object")
        shoff = struct.unpack_from("<I", raw, 32)[0]
        entsize, count, names = struct.unpack_from("<HHH", raw, 46)
        if entsize != 40 or not count or names >= count or shoff + count * 40 > len(raw):
            raise ValueError("invalid section table")
        headers = [struct.unpack_from("<10I", raw, shoff + i * 40) for i in range(count)]
        if headers[names][1] != 3:
            raise ValueError("invalid section-name string table")
        for h in headers[1:]:
            if h[1] != 8 and h[4] + h[5] > len(raw):
                raise ValueError("truncated section")
            expected = {2: 16, 4: 12, 9: 8}.get(h[1])
            if expected and (h[9] != expected or h[5] % expected):
                raise ValueError("invalid record table layout")
        symtabs = [i for i, h in enumerate(headers) if h[1] == 2]
        if len(symtabs) != 1:
            raise ValueError("unsupported symbol table multiplicity")
        symidx = symtabs[0]
        symtab = headers[symidx]
        if symtab[6] >= count or headers[symtab[6]][1] != 3:
            raise ValueError("invalid symbol string-table link")
        nsyms = symtab[5] // 16
        if not nsyms or symtab[7] > nsyms:
            raise ValueError("invalid symbol table local boundary")

        def string_at(table, offset):
            if offset >= table[5] or b"\0" not in raw[table[4] + offset:table[4] + table[5]]:
                raise ValueError("invalid string-table offset")

        for h in headers:
            string_at(headers[names], h[0])
        for i in range(nsyms):
            nameoff, _, _, _, _, secidx = struct.unpack_from("<IIIBBH", raw, symtab[4] + i * 16)
            string_at(headers[symtab[6]], nameoff)
            if secidx >= count and secidx not in (0xFFF1, 0xFFF2):
                raise ValueError("invalid symbol section index")
        for h in headers:
            if h[1] not in (4, 9):
                continue
            if h[6] != symidx or not 0 < h[7] < count:
                raise ValueError("invalid relocation table link/target")
            for at in range(h[4], h[4] + h[5], h[9]):
                off, info = struct.unpack_from("<II", raw, at)
                if info >> 8 >= nsyms or off >= headers[h[7]][5]:
                    raise ValueError("invalid relocation symbol/offset")
        data, sections, symbols, relocs = read_elf(Path(path))
        alloc = {i: s["name"] for i, s in enumerate(sections) if headers[i][2] & 2}
        if len(set(alloc.values())) != len(alloc):
            raise ValueError("ambiguous allocated section names")
        fs = [s for s in symbols if s["name"] == func and s["type"] == 2 and s["shndx"] in alloc]
        if len(fs) != 1:
            raise ValueError("missing or ambiguous function " + func)
        f = fs[0]
        sec = sections[f["shndx"]]
        start = f["value"] & ~1
        following = [s["value"] & ~1 for s in symbols if s["type"] == 2 and
                     s["shndx"] == f["shndx"] and not s["name"].startswith("$") and
                     (s["value"] & ~1) > start]
        end = start + f["size"] if f["size"] else min(following, default=sec["size"])
        if not 0 <= start < end <= sec["size"] or not headers[f["shndx"]][2] & 4:
            raise ValueError("invalid function bounds")
        aliases = [s for s in symbols if s is not f and s["type"] == 2 and
                   s["name"] not in ("$a", "$t", "$d") and
                   s["shndx"] == f["shndx"] and (s["value"] & ~1) == start]
        if aliases:
            raise ValueError("ambiguous function bounds")

        def target(s):
            idx = s["shndx"]
            if idx == 0:
                if not s["name"]:
                    raise ValueError("unnamed undefined relocation target")
                section = "UNDEF"
            elif idx == 0xFFF1:
                section = "ABS"
            elif idx in alloc:
                section = alloc[idx]
            else:
                raise ValueError("unsupported relocation target section")
            return (s["name"], section, s["value"], s["type"], s["bind"])

        native = []
        for i, name in sorted(alloc.items(), key=lambda item: item[1]):
            s, h = sections[i], headers[i]
            if s["type"] not in (1, 8):
                raise ValueError("unsupported allocated section type")
            rs = []
            for off, kind, sym, addend in relocs.get(i, []):
                if kind not in BRANCH_RELOCS | {2}:
                    raise ValueError("unsupported native relocation " + str(kind))
                width = 4  # includes XPC25 and the two-halfword THM_XPC22
                if off < 0 or off + width > s["size"]:
                    raise ValueError("relocation outside section")
                rs.append((off, kind, target(sym), addend))
            payload = None if s["type"] == 8 else data[s["off"]:s["off"] + s["size"]].hex()
            native.append((name, s["type"], h[2], h[8], s["size"], payload, sorted(rs, key=repr)))
        return dict(function=(func, alloc[f["shndx"]], start, end, f["value"] & 1), sections=native)
    except (IndexError, KeyError, StopIteration, struct.error, UnicodeError) as exc:
        raise ValueError("xray: malformed native ELF") from exc


def require_native_parity(observed, stock, func):
    left, right = native_signature(observed, func), native_signature(stock, func)
    if left != right:
        raise ValueError("xray: guarded observer native output differs from stock sp1p6 for " + func)
    return digest(json.dumps(left, sort_keys=True).encode())


def validate_trace(text, func):
    """Check framing/operand completeness before the permissive legacy parser."""
    if not text or not text.endswith("\n"):
        raise ValueError("xray: incomplete trace")
    known = set("FPZEDGKYULQOMBIANHSCRXWV")
    phase, owner, pending, final_count = None, None, 0, 0
    seen = {}
    for line in text.splitlines():
        tag, _, rest = line.partition(" ")
        if tag not in known or tag == "W" and rest == "overflow":
            raise ValueError("xray: unsupported or truncated trace record " + tag)
        if pending and tag != "A":
            raise ValueError("xray: incomplete trace arguments")
        if tag == "A":
            if pending <= 0 or len(bytes.fromhex(rest)) != 14:
                raise ValueError("xray: unexpected trace argument")
            pending -= 1
        elif tag == "I":
            if phase not in ("P", "Z"):
                raise ValueError("xray: instruction outside trace section")
            ptr, header = rest.split()
            int(ptr, 16)
            header = bytes.fromhex(header)
            if len(header) != 46:
                raise ValueError("xray: incomplete instruction header")
            pending = struct.unpack_from("<h", header, 44)[0]
            if pending < 0:
                raise ValueError("xray: invalid trace argument count")
        elif tag in ("F", "P", "Z"):
            if phase is not None:
                raise ValueError("xray: unterminated trace section")
            if tag == "P":
                phase, seen = "P", {t: set() for t in ("N", "H", "S", "C")}
            elif tag == "Z":
                phase, owner = "Z", rest
        elif tag in ("N", "H", "S", "C"):
            if phase != "P":
                raise ValueError("xray: graph record outside pass")
            if tag in ("N", "H"):
                keys = [rest.split()[0]]
            elif tag == "C":
                keys = [x.split("=", 1)[0] for x in rest.split()]
                # An empty C is valid for a class with no virtual registers.
                keys.append("record")
            else:
                keys = ["record"]
            for key in keys:
                if key in seen[tag]:
                    raise ValueError("xray: duplicate graph record")
                seen[tag].add(key)
        elif tag == "R":
            if phase != "P" or not seen["S"] or "record" not in seen["C"] or rest not in ("0", "1"):
                raise ValueError("xray: incomplete graph pass")
            phase = None
        elif tag == "V":
            values = rest.split()
            if len(values) != 2:
                raise ValueError("xray: incomplete scheduler pressure record")
            list(map(int, values))
        elif tag == "E":
            if phase != "Z" or rest != owner:
                raise ValueError("xray: invalid final trace terminator")
            if rest == func:
                final_count += 1
            phase = None
    if phase or pending or final_count != 1:
        raise ValueError("xray: incomplete final trace for " + func)


def validate_graphs(passes, finals, func):
    """Reject omissions that otherwise silently become plausible model input."""
    ps, fs = [p for p in passes if p.func == func], [f for f in finals if f.func == func]
    if not ps or len(fs) != 1 or not fs[0].pcode:
        raise ValueError("xray: incomplete function trace for " + func)
    last = {}
    for p in ps:
        expected = set(range(p.nreal, p.nvirt))
        if set(p.nodes) != expected or set(p.color) != expected or p.ok not in (0, 1):
            raise ValueError("xray: incomplete graph nodes/colors")
        if any(not all(k in n for k in ("L", "D", "C")) for n in p.nodes.values()):
            raise ValueError("xray: incomplete spill cost records")
        active = {v for v, n in p.nodes.items() if not n["flags"] & 4}
        if len(p.push) != len(set(p.push)) or set(p.push) != active:
            raise ValueError("xray: incomplete simplify stack")
        if p.ok and any(not 0 <= p.color[v][0] < p.nreal for v in active):
            raise ValueError("xray: invalid successful coloring")
        if len(p.order) != len(set(p.order)) or [x for b in p.blocks for x in b] != p.order:
            raise ValueError("xray: ambiguous instruction identity")
        last[p.cls] = p
    if any(not p.ok for p in last.values()):
        raise ValueError("xray: no successful final coloring")
    ptrs = [p[0] for p in fs[0].pcode]
    if len(ptrs) != len(set(ptrs)):
        raise ValueError("xray: ambiguous final instruction identity")


def guarded_observation(root, source, func, flags, includes, wibo, build, all_passes=False, debug=False):
    """Fresh private observer and direct stock p6 compile, with no cache hits."""
    root, source, wibo = Path(root), Path(source), Path(wibo)
    stock5 = root / "tools/bin/mwccarm" / P5 / "mwccarm.exe"
    stock6 = root / "tools/bin/mwccarm" / P6 / "mwccarm.exe"
    check_stock(stock5, P5)
    check_stock(stock6, P6)
    clang = shutil.which("clang")
    if not clang:
        raise ValueError("xray: clang is required for the guarded observer")
    runtime = [stock5, stock6, wibo, Path(clang), root / "tools/xray/hook.c",
               root / "tools/xray.py", Path(__file__)]
    for directory in (stock5.parent, stock6.parent):
        runtime += sorted(p for p in directory.iterdir() if p.suffix.lower() == ".dll")
    env = dict(os.environ)
    before = input_identity(source, includes, flags, runtime, env)
    with tempfile.TemporaryDirectory(prefix="xray-sp6-") as tmp:
        td = Path(tmp)
        exe = build(directory=td / "observer", rw_guard=True)
        private_files = [exe] + sorted(exe.parent.glob("*.dll"))
        private_identity = {str(p): digest(p.read_bytes()) for p in private_files}
        dump, obj, stock = td / "trace.txt", td / "observed.o", td / "stock.o"
        observed_flags = list(flags) + (["-g"] if debug else [])
        observed_env = dict(env, MWCC_XRAY=str(dump), MWCC_XRAY_ALL="1" if all_passes else "0")
        r = subprocess.run([str(wibo), str(exe), *observed_flags, "-c", str(source), "-o", str(obj)],
                           capture_output=True, text=True, cwd=root, env=observed_env)
        if r.returncode or not dump.is_file() or not obj.is_file():
            raise ValueError("COMPILE ERROR: guarded observer output missing\n" + (r.stdout + r.stderr).strip())
        r = subprocess.run([str(wibo), str(stock6), *flags, "-c", str(source), "-o", str(stock)],
                           capture_output=True, text=True, cwd=root, env=env)
        if r.returncode or not stock.is_file():
            raise ValueError("COMPILE ERROR: stock sp1p6 output missing\n" + (r.stdout + r.stderr).strip())
        after = input_identity(source, includes, flags, runtime, dict(os.environ))
        if before != after or private_identity != {str(p): digest(p.read_bytes()) for p in private_files}:
            raise ValueError("xray: diagnostic inputs changed during compilation")
        signature = require_native_parity(obj, stock, func)
        text, object_bytes = dump.read_text(), obj.read_bytes()
        validate_trace(text, func)
        proof = dict(profile=PROFILE, native_parity=True, identity=before, native_signature=signature,
                     debug=bool(debug), observed_flags=observed_flags, stock_flags=list(flags),
                     observer=private_identity, observed_object=digest(object_bytes),
                     stock_object=digest(stock.read_bytes()), trace=digest(text.encode()))
        return text, object_bytes, proof
