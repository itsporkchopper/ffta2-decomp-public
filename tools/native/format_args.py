"""Printf-style calls that pass fewer arguments than their format uses.

mwcc never checks a variadic call against its format, so the C can leave out
a value the ROM passes anyway: a register still holds it from code just
before the call. The match is byte-identical; a native build
formats whatever its own register or stack holds. This lists such calls.

    python3 tools/native/format_args.py [-v]

The format is a string literal or a data symbol, read from the extracted
module that holds it (extract/usa/arm9, arm9_overlays). Each line:
FILE:LINE FUNC CALLEE format-uses N passes M "FORMAT", or FILE:LINE CALLEE
passes N argument(s), no format (the format itself arrives in a register).
"""
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
from modules import load_modules  # noqa: E402

# callee -> index of its format argument
PRINTF = {"OS_SPrintf": 1, "OS_SNPrintf": 2, "OS_Printf": 0, "OS_TPrintf": 0, "sprintf": 1, "snprintf": 2}
SPEC = re.compile(rb"%(?:%|[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(?:hh|h|ll|l|L|z|j|t)?([diouxXcspfFeEgGaAn]))")
DEF = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*\)\s*\{?\s*$")


def module_bytes():
    """[(start, end, bytes)] for every extracted module."""
    out = []
    ext = ROOT / "extract" / "usa"
    for m in load_modules(ROOT):
        if m.base is None:
            continue
        if m.name == "main":
            path = ext / "arm9" / "arm9.bin"
        elif m.name in ("itcm", "dtcm"):
            path = ext / "arm9" / (m.name + ".bin")
        else:
            path = ext / "arm9_overlays" / (m.name + ".bin")
        if path.exists():
            data = path.read_bytes()
            out.append((m.base, m.base + len(data), data, m.name))
    return out


def symbols():
    out = {}
    for m in load_modules(ROOT):
        for s in m.symbols:
            out.setdefault(s.name, []).append((m.name, s.addr))
    return out


def c_string(mods, module, addr):
    for start, end, data, name in mods:
        if name == module and start <= addr < end:
            i = addr - start
            j = data.find(b"\0", i)
            return data[i:j if j >= 0 else i + 256]
    return None


def uses(fmt):
    n = 0
    for m in SPEC.finditer(fmt):
        if m.group(0) == b"%%":
            continue
        n += 1 + (m.group(1) == b"*") + (m.group(2) == b"*")
    return n


def split_args(text, start):
    """Top-level arguments of the call whose '(' is at text[start]."""
    depth, args, cur, i = 0, [], [], start
    in_str = None
    while i < len(text):
        c = text[i]
        if in_str:
            cur.append(c)
            if c == "\\":
                cur.append(text[i + 1])
                i += 1
            elif c == in_str:
                in_str = None
        elif c in "\"'":
            in_str = c
            cur.append(c)
        elif c == "(":
            depth += 1
            if depth > 1:
                cur.append(c)
        elif c == ")":
            depth -= 1
            if depth == 0:
                args.append("".join(cur).strip())
                return [a for a in args if a], i
            cur.append(c)
        elif c == "," and depth == 1:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(c)
        i += 1
    return None, i


def literal(arg):
    parts = re.findall(r'"((?:[^"\\]|\\.)*)"', arg)
    if not parts or re.sub(r'"(?:[^"\\]|\\.)*"', "", arg).strip():
        return None
    return "".join(parts).encode("latin-1").decode("unicode_escape").encode("latin-1")


def main():
    verbose = "-v" in sys.argv
    mods, syms = module_bytes(), symbols()
    call = re.compile(r"\b(" + "|".join(PRINTF) + r")\s*\(")
    found = unknown = 0
    for path in sorted((ROOT / "src").rglob("*.c")):
        text = path.read_text(errors="replace")
        nocomment = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
        nocomment = re.sub(r"//[^\n]*", "", nocomment)
        module = path.parent.name
        for m in call.finditer(nocomment):
            line_start = nocomment.rfind("\n", 0, m.start()) + 1
            if re.match(r"\s*extern\b", nocomment[line_start:m.start()]) or \
                    re.search(r"\b(?:void|s32|u32|int)\s*$", nocomment[line_start:m.start()]):
                continue  # a declaration
            args, _ = split_args(nocomment, m.end() - 1)
            if args is None:
                continue
            fi = PRINTF[m.group(1)]
            if len(args) <= fi:  # not even the format: the ROM passes it in a register
                line = nocomment.count("\n", 0, m.start()) + 1
                found += 1
                print("%s:%d %s passes %d argument(s), no format" % (path.relative_to(ROOT), line, m.group(1), len(args)))
                continue
            fmt = literal(args[fi])
            name = re.sub(r"^\(.*?\)\s*", "", args[fi]).strip("& ")
            if fmt is None and name in syms:
                cands = syms[name]
                at = [c for c in cands if c[0] == module] or [c for c in cands if c[0] == "main"] or cands
                fmt = c_string(mods, at[0][0], at[0][1])
            line = nocomment.count("\n", 0, m.start()) + 1
            func = ""
            for ln in reversed(nocomment[:m.start()].splitlines()):
                d = DEF.match(ln)
                if d:
                    func = d.group(1)
                    break
            rel = path.relative_to(ROOT)
            if fmt is None:
                unknown += 1
                if verbose:
                    print("%s:%d %s %s format unknown (%s)" % (rel, line, func, m.group(1), args[fi]))
                continue
            need, have = uses(fmt), len(args) - fi - 1
            if need > have:
                found += 1
                print('%s:%d %s %s format-uses %d passes %d "%s"' % (rel, line, func, m.group(1), need, have,
                                                                      fmt.decode("latin-1")))
    print("%d calls pass too few arguments; %d formats not resolved" % (found, unknown), file=sys.stderr)
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
