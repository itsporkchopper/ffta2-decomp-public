"""Translate MWCC's DOS dependency files for Ninja and the object cache."""
from __future__ import annotations

import hashlib
import os
import re
import tempfile
from pathlib import Path

ROOTS = ("src", "include", "libs")
NAMESPACE = "build/mwcc-namespace"
INCLUDE_INVENTORY = "build/mwcc-include-inventory"
ALWAYS = "build/mwcc-always"

# Wibo emits Windows path separators and Make-escaped spaces. The target's
# separator is the colon followed by whitespace, unlike a drive colon.
RULE = re.compile(r"^.+?:[ \t]+(.*)$")
WORD = re.compile(r"(?:\\[ \t]|[^ \t])+")
CONTROL = re.compile(rb"[\x00-\x08\x0b\x0c\x0e-\x1f\x7f]")
TOKENS = re.compile(rb"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
DIRECTIVE = re.compile(rb"^[ \t\v\f]*[#][ \t\v\f]*(include(?:_next)?|import|embed)\b([^\n]*)", re.M)
QUOTED_INCLUDE = re.compile(rb'^[ \t]*"([^"\n]+)"[ \t]*$')


def atomic_write(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as temp:
        name = Path(temp.name)
        try:
            temp.write(data)
            temp.close()
            name.replace(path)
        finally:
            name.unlink(missing_ok=True)


def trackable_path(path: Path) -> bool:
    # MWCC leaves tabs and several other separators unescaped. They can make
    # two existing files look like the two halves of one real dependency.
    return not any(character in str(path) for character in "\r\n\t:\\")


def _shadow_name(name: str) -> str | None:
    # Wibo tries exact spelling before a case-insensitive lookup. Keep the
    # full inventory for names with less predictable normalization.
    if not name.isascii() or name.endswith((".", " ")):
        return None
    return name.lower()


def _write_stamp(path: Path, digest: bytes, safe: bool) -> None:
    data = (b"precise\n" if safe else b"unsafe\n") + digest + b"\n"
    if not path.exists() or path.read_bytes() != data:
        atomic_write(path, data)


def write_namespace(path: Path, inventory: Path | None = None) -> None:
    """Record potential include shadows and the optional configure inventory."""
    all_names = hashlib.sha256()
    candidates: dict[str, list[bytes]] = {}
    safe = True
    simple_names = True

    def scan_error(error):
        raise error

    for root in map(Path, ROOTS):
        if root.is_symlink():
            safe = False
            continue
        if not root.exists():
            continue
        for directory, dirs, files in os.walk(root, onerror=scan_error):
            dirs.sort()
            for kind, names in ((b"d", dirs), (b"f", sorted(files))):
                for name in names:
                    entry = Path(directory) / name
                    record = kind + os.fsencode(str(entry)) + b"\0"
                    all_names.update(record)
                    spelling = _shadow_name(name)
                    if spelling is None:
                        simple_names = False
                    else:
                        candidates.setdefault(spelling, []).append(record)
                    # Symlink targets can move without changing a name here.
                    if entry.is_symlink() or not trackable_path(entry):
                        safe = False

    full_digest = all_names.hexdigest().encode()
    digest = full_digest
    if safe and simple_names:
        shadows = hashlib.sha256(b"MWCC include shadows v1\0")
        for spelling in sorted(candidates):
            group = candidates[spelling]
            if len(group) > 1:
                for record in sorted(group):
                    shadows.update(record)
        digest = shadows.hexdigest().encode()
    _write_stamp(path, digest, safe)
    if inventory is not None:
        _write_stamp(inventory, full_digest, safe)


def _dependency_path(word: str, root: Path) -> Path:
    name = re.sub(r"\\([ \t])", r"\1", word)
    if re.match(r"^[A-Za-z]:", name):
        if name[:2].lower() != "z:" or name[2:3] not in ("/", "\\"):
            raise ValueError("unmapped MWCC drive")
        name = name[2:]
    path = (root / name.replace("\\", "/")).resolve(strict=True)
    if not path.is_file():
        raise ValueError("dependency is not a file")
    return path


def dependencies(raw: Path, source: Path, root: Path) -> list[Path]:
    """Read the single rule left by a successful compile."""
    lines = raw.read_text().replace("\\\n", "").strip().splitlines()
    rule = RULE.fullmatch(lines[0]) if len(lines) == 1 else None
    if rule is None:
        raise ValueError("expected a single MWCC dependency rule")
    paths = sorted({_dependency_path(word, root) for word in WORD.findall(rule[1])})
    if source.resolve(strict=True) not in paths:
        raise ValueError("MWCC dependency rule omitted the source")
    return paths


def relative_paths(paths: list[Path], root: Path) -> list[Path]:
    return sorted(path.relative_to(root) if path.is_relative_to(root) else path for path in paths)


def inside_namespace(path: Path, root: Path) -> bool:
    return any(path.is_relative_to(root / name) for name in ROOTS)


def _literal_includes(source: bytes) -> bool:
    for directive, args in DIRECTIVE.findall(source):
        quoted = QUOTED_INCLUDE.fullmatch(args)
        if directive != b"include" or not quoted:
            return False
        name = os.fsdecode(quoted[1])
        if (name.startswith("/") or name.endswith("/") or not trackable_path(Path(name))
                or any(_shadow_name(part) is None for part in name.split("/"))):
            return False
    return True


def supported_includes(source: bytes) -> bool:
    """Allow literal quoted lookups that cannot escape the tracked trees."""
    # MWCC accepts wide encodings and can ignore DOS control bytes.
    if CONTROL.search(source):
        return False
    source = source.removeprefix(b"\xef\xbb\xbf").replace(b"\r\n", b"\n").replace(b"\r", b"\n")
    source = source.replace(b"\\\n", b"")
    if any(marker in source for marker in (b"??=", b"??/", b"%:", b"__has_include")):
        return False

    def preserve_lines(match):
        value = match[0]
        return b" " + b"\n" * value.count(b"\n") if value.startswith(b"/") else value

    def collapse_comment(match):
        value = match[0]
        return b" " if value.startswith(b"/") else value

    # A block comment can continue a directive across physical lines.
    return (_literal_includes(TOKENS.sub(preserve_lines, source))
            and _literal_includes(TOKENS.sub(collapse_comment, source)))


def _escape(path: Path) -> str:
    return str(path).replace("$", "$$").replace("#", r"\#").replace(" ", r"\ ")


def write_depfile(out: Path, paths: list[Path]) -> None:
    rule = f"{_escape(out)}: {' '.join(map(_escape, paths))}\n"
    atomic_write(out.with_name(out.name + ".d"), os.fsencode(rule))
