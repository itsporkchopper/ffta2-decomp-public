"""The game's modules as the matching build sees them: for each module
(main, itcm, dtcm, ovNNN) its delinked source files and its symbols, read
from config/usa/arm9 at call time (src/ moves; delinks.txt is the truth).

    from modules import load_modules
    for m in load_modules(root): m.name, m.base, m.sources, m.symbols

Run directly for a summary:  python3 tools/native/modules.py
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CONFIG = ROOT / "config" / "usa" / "arm9"

_SYM = re.compile(r"^(\S+)\s+kind:(\w+)(?:\(([^)]*)\))?.*\baddr:0x([0-9a-fA-F]+)")


class Symbol(object):
    __slots__ = ("name", "kind", "attrs", "addr")

    def __init__(self, name, kind, attrs, addr):
        self.name, self.kind, self.attrs, self.addr = name, kind, attrs, addr

    def __repr__(self):
        return "Symbol(%s %s 0x%08x)" % (self.name, self.kind, self.addr)


class Module(object):
    def __init__(self, name, config_dir):
        self.name = name
        self.dir = config_dir
        self.sources = []    # repo-relative paths, delinks order
        self.sections = {}   # module sections: name -> (start, end)
        self.source_sections = {}  # source -> {section: (start, end)}
        self.symbols = []
        self._read()

    def _read(self):
        current = None
        for line in (self.dir / "delinks.txt").read_text().splitlines():
            if not line.strip():
                continue
            if not line[0].isspace():
                current = line.rstrip(":")
                self.sources.append(current)
                continue
            parts = line.split()
            if parts[0].startswith("."):
                kv = dict(p.split(":", 1) for p in parts[1:] if ":" in p)
                span = (int(kv["start"], 16), int(kv["end"], 16))
                if current is None:
                    self.sections[parts[0]] = span
                else:
                    self.source_sections.setdefault(current, {})[parts[0]] = span
        for line in (self.dir / "symbols.txt").read_text().splitlines():
            m = _SYM.match(line)
            if m:
                self.symbols.append(Symbol(m.group(1), m.group(2), m.group(3) or "", int(m.group(4), 16)))

    @property
    def base(self):
        return min(s for s, _ in self.sections.values()) if self.sections else None

    def functions(self):
        return [s for s in self.symbols if s.kind == "function"]


def load_modules(root=ROOT):
    config = Path(root) / "config" / "usa" / "arm9"
    mods = [Module("main", config)]
    for sub in ("itcm", "dtcm"):
        mods.append(Module(sub, config / sub))
    for d in sorted((config / "overlays").iterdir()):
        if (d / "delinks.txt").exists():
            mods.append(Module(d.name, d))
    return mods


def main():
    total_src = total_fn = 0
    for m in load_modules():
        base = "0x%08x" % m.base if m.base is not None else "-"
        c = sum(1 for s in m.sources if s.endswith(".c"))
        a = sum(1 for s in m.sources if s.endswith(".s"))
        fn = len(m.functions())
        total_src += len(m.sources)
        total_fn += fn
        print("%-6s base %s  sources %5d (C %5d, asm %3d)  functions %5d" % (m.name, base, len(m.sources), c, a, fn))
    print("total  sources %d  functions %d" % (total_src, total_fn))
    return 0


if __name__ == "__main__":
    sys.exit(main())
