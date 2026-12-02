"""The functions the HAL defines in C (port/hal/*.c), with their parameter
counts, read from their definitions: for the function table's native
entries and the ABI census of calls into them (the assembly routines have
no game C definition to compare calls against).

    from hal_functions import hal_functions; hal_functions() -> {name: params}
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DEF = re.compile(r"^(?:__attribute__\(\(\w+\)\)\s+)?(?:static\s+)?[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\(([^)]*)\)\s*\{", re.M)


def hal_word_results():
    """HAL functions returning a word (not void): their r0 is a result."""
    out = set()
    for f in sorted((ROOT / "port" / "hal").glob("*.c")):
        for m in DEF.finditer(f.read_text()):
            head = m.group(0)
            if not head.lstrip().startswith(("static", "void ")) and not re.match(r"^(?:__attribute__\(\(\w+\)\)\s+)?void\b", head):
                out.add(m.group(1))
    return out


def hal_functions():
    out = {}
    for f in sorted((ROOT / "port" / "hal").glob("*.c")):
        for m in DEF.finditer(f.read_text()):
            if m.group(0).lstrip().startswith("static"):
                continue
            args = m.group(2).strip()
            out[m.group(1)] = 0 if args in ("", "void") else args.count(",") + 1
    return out
