"""A source of the game's side preprocessed as the build compiles it (clang's preprocessor for the
DS target, the game's includes and the port's forced include, line markers kept), GNU C's
extensions mapped to ISO C for the parser; of the pragmas, pack stays.

ffta2 native port: adapted from khdays-port port/tools/references/preprocess.py (MIT; see
port/THIRD_PARTY.md). MSVC's `cl /E /Zp4` became `clang -E` for armv5te; the layout rules
(4-byte pointers, members aligned to at most 4) stay in layout.py and the host compile flags.
"""

from __future__ import annotations

import hashlib
import os
import re
import shutil
import subprocess
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional

ROOT = Path(__file__).resolve().parents[3]
PORT = ROOT / "port"


def decomp_defines() -> List[str]:
    """compat/decomp_defines.txt: the definitions, one per line (none when absent)."""
    path = PORT / "compat" / "decomp_defines.txt"
    if not path.exists():
        return []
    text = path.read_text(encoding="utf-8")
    return [line.strip() for line in text.splitlines() if line.strip() and not line.lstrip().startswith("#")]


@dataclass
class Flags:
    """What the game's side is preprocessed with."""

    includes: List[Path] = field(default_factory=list)
    defines: List[str] = field(default_factory=list)
    forced: List[Path] = field(default_factory=list)

    @staticmethod
    def game_side() -> "Flags":
        return Flags(
            includes=[PORT / "compat" / "include", ROOT / "include"],
            defines=decomp_defines(),
            forced=[PORT / "compat" / "decomp_compat.h"],
        )

    def arguments(self) -> List[str]:
        return (
            [f"-I{p}" for p in self.includes]
            + [f"-D{d}" for d in self.defines]
            + [a for p in self.forced for a in ("-include", str(p))]
        )


PRAGMA = re.compile(r"^[ \t]*#[ \t]*pragma\b(?![ \t]+pack\b).*$", re.M)
INLINE = re.compile(r"\b__inline(?:__)?\b")
ASM_LABEL = re.compile(r"\b__asm__\s*\(\s*\"[^\"]*\"\s*\)")
EXTENSION = re.compile(r"\b__extension__\b")
RESTRICT = re.compile(r"\b__restrict(?:__)?\b")


TYPEOF = re.compile(r"\b(?:typeof|__typeof__)\s*\(\s*(\w+)\s*\)")
# a label just before the block's closing brace (mwcc and GNU C accept it,
# C17 does not): an empty statement after it; line markers may sit between
LABEL_AT_END = re.compile(r"^(\s*\w+\s*:)((?:\s*\n#[^\n]*)*\s*\})", re.M)
TYPEDEF_NAME = re.compile(r"\btypedef\b[^;{}]*?\b(\w+)\s*;")


def _typeof(text: str) -> str:
    """`typeof(name)` of an object the file declares `extern T name;`: T
    (pycparser has no typeof)."""

    def sub(m):
        decl = re.search(r"\bextern\s+((?:[^;{}]|\{[^{}]*\})*?)\b" + re.escape(m.group(1)) + r"\s*;", text)
        if decl is None:
            raise PreprocessError(f"typeof({m.group(1)}): no `extern T {m.group(1)};` to take T from")
        return decl.group(1).strip()

    return TYPEOF.sub(sub, text)


def _typedef_labels(text: str) -> str:
    """A label that is also a typedef's name (`s8:` / `goto s8;`): renamed,
    since the parser reads the name as the type."""
    names = set(TYPEDEF_NAME.findall(text))
    for name in sorted(names):
        if re.search(r"\bgoto\s+" + name + r"\s*;", text):
            text = re.sub(r"\bgoto\s+" + name + r"\s*;", f"goto {name}__label;", text)
            text = re.sub(r"^(\s*)" + name + r"\s*:(?!:)", rf"\1{name}__label:", text, flags=re.M)
    return text


LONG_LONG = re.compile(r"\blong\s+long\b")
LONG = re.compile(r"\blong\b(?!\s+double\b)")


def _long_is_32(text: str) -> str:
    """`long` is 4 bytes on the DS and 8 on arm64: spelt int (`long long`
    and `long double` kept)."""
    text = LONG_LONG.sub("__LL__", text)
    text = LONG.sub("int", text)
    text = re.sub(r"\bint\s+int\b", "int", text)  # `long int`
    return text.replace("__LL__", "long long")


ALLOCA_DECL = re.compile(r"\bextern\s+void\s*\*\s*__alloca\s*\([^)]*\)\s*;")


def iso_dialect(text: str) -> str:
    """GNU C's extensions in the preprocessed text mapped to ISO C for the parser
    (`__attribute__` is defined away by the forced include)."""
    text = PRAGMA.sub("", text)
    text = INLINE.sub("inline", text)
    text = ASM_LABEL.sub("", text)
    text = EXTENSION.sub("", text)
    text = RESTRICT.sub("restrict", text)
    text = ALLOCA_DECL.sub("", text)  # mwcc's alloca: a macro (khdays_references.h)
    text = _long_is_32(text)
    text = _typeof(text)
    text = _typedef_labels(text)
    return LABEL_AT_END.sub(r"\1;\2", text)


class PreprocessError(Exception):
    pass


def compiler(env: Optional[Dict[str, str]] = None) -> str:
    cc = shutil.which("clang")
    if cc is None:
        raise PreprocessError("no clang on PATH")
    return cc


def clang_fingerprint(arguments: List[str], *, cwd: Path):
    """Fingerprint the driver, invocation and environment that select Clang's inputs."""
    version = subprocess.check_output([arguments[0], "--version"], cwd=cwd)
    digest = hashlib.sha256(version)
    for argument in arguments:
        digest.update(os.fsencode(argument) + b"\0")
    for name in ("DEVELOPER_DIR", "SDKROOT", "MACOSX_DEPLOYMENT_TARGET", "CPATH", "C_INCLUDE_PATH"):
        digest.update(os.fsencode(os.environ.get(name, "")) + b"\0")
    return digest


CLANG_ARGS = ["-E", "-target", "armv5te-none-eabi", "-std=gnu99", "-fsigned-char", "-fdeclspec"]


def preprocess(
    source: Path, flags: Flags, env: Optional[Dict[str, str]] = None, cl: Optional[str] = None, raw: bool = False
) -> str:
    """`source` preprocessed (line markers kept), in ISO C's dialect -- or as
    the preprocessor wrote it, `raw`."""
    args = [cl or compiler(env)] + CLANG_ARGS + flags.arguments()
    if source.suffix != ".c":
        raise PreprocessError(f"{source}: only C is the type pass's")
    r = subprocess.run(args + [str(source)], cwd=ROOT, capture_output=True, text=True, errors="replace")
    if r.returncode:
        raise PreprocessError(f"{source}: the preprocessor failed:\n{r.stderr.strip()[:2000]}")
    return r.stdout if raw else iso_dialect(r.stdout)
