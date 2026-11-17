"""Native parity gates for the p5+RW-guard allocation observer.

This observer supplies bounded diagnostics, never matching authority. No
guarded binary, trace, or attestation is reused between runs.
"""
import hashlib
import json
import re
import struct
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
    includes = [Path(p).resolve() for p in includes]
    files = {}

    def visit(path):
        path = Path(path).resolve()
        if str(path) in files:
            return
        data = path.read_bytes()
        files[str(path)] = digest(data)
        text = data.decode("utf-8")
        text = re.sub(r"\\\r?\n", "", text)
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
        for match in re.finditer(r"^\s*#\s*(?:include|include_next)\b([^\n]*)", text, re.M):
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
    return dict(source=str(Path(source).resolve()), files=files, includes=list(map(str, includes)),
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
        for h in headers[1:]:
            if h[1] != 8 and h[4] + h[5] > len(raw):
                raise ValueError("truncated section")
            if h[1] in (2, 4, 9) and (not h[9] or h[5] % h[9]):
                raise ValueError("invalid record table")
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
                width = 2 if kind in (15, 16) else 4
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
