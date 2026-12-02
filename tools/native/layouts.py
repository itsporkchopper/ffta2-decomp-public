"""Layout census: every record the game's C lays out, compared between the
DS (the original source, clang for armv5te) and the host (the rewritten
source, clang for arm64 with the port's flags). A difference in a size or a
member's offset means the host reads the game's memory wrongly.

    python3 tools/native/layouts.py [-j N] [--module M] [-v]

Run after tools/native/prepare.py. Writes build/native/layouts.txt (every
difference) and prints a summary. Records are matched per source by name, or
for an unnamed one by the file that defines it and its member names.
The DS side is clang's ARM layout with mwcc's two departures from the EABI
applied: 64-bit members aligned to 4 and MSVC-style bit-fields (both checked
against mwccarm output).
"""
import argparse
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from modules import ROOT, load_modules  # noqa: E402
from prepare import GEN, HOST_CFLAGS  # noqa: E402

DS_FLAGS = ["-target", "armv5te-none-eabi", "-std=gnu99", "-fsigned-char", "-fdeclspec", "-w",
            "-fpack-struct=4", "-mms-bitfields",  # mwcc's 64-bit and bit-field rules
            "-Iinclude", "-include", "port/compat/decomp_compat.h"]
DUMP = ["-fsyntax-only", "-Xclang", "-fdump-record-layouts-complete"]
HEAD = re.compile(r"^\s*0 \| (struct|union) (.*)$")
MEMBER = re.compile(r"^\s*(\d+)(?::(\d+)-(\d+))? \|   (.*\S)\s*$")
SIZE = re.compile(r"\[sizeof=(\d+), (?:dsize=\d+, )?align=(\d+)")
UNNAMED = re.compile(r"\(unnamed at ([^:]+):")
SKIP = ("__va_list", "__NSConstantString_tag", "khdays_")


ANON = re.compile(r"\((?:unnamed|anonymous) (?:struct|union)? ?at [^)]*?([^/\s]+):(\d+):\d+\)")


def base_paths(text):
    """Unnamed records carry their file's path, which differs between the two
    sides (the host compiles the rewritten copy): keep the base name."""
    return re.sub(r"at [^\s:()]*/([^/\s:()]+):", r"at \1:", text)


def member_name(decl):
    """A member's name; an unnamed struct or union member is "anon" (its
    path and line differ on the host, which compiles the rewritten copy)."""
    a = ANON.search(decl)
    if a and decl.rstrip().endswith(")"):
        return "anon"  # its line moves in the rewritten copy; offsets still compare
    return decl.split()[-1]


def records(text):
    """[(name, [(offset, bits, member)], size)] in dump order; nested members
    (more indented) are left out, their record is dumped on its own."""
    out = []
    for block in text.split("*** Dumping AST Record Layout")[1:]:
        lines = block.strip("\n").splitlines()
        if not lines:
            continue
        m = HEAD.match(lines[0])
        s = SIZE.search(block)
        if m is None or s is None:
            continue
        name = base_paths(m.group(2))
        if any(k in name for k in SKIP):
            continue
        members = []
        for line in lines[1:]:
            mm = MEMBER.match(line)
            if mm and not mm.group(4).startswith(" "):
                bits = "%s-%s" % (mm.group(2), mm.group(3)) if mm.group(2) else ""
                members.append((int(mm.group(1)), bits, member_name(base_paths(mm.group(4)))))
        out.append((name, members, int(s.group(1))))
    return out


def keyed(recs):
    """Records by name; an unnamed one by its file and member names (the two
    compilers dump unnamed records in different orders), numbered when one
    file has several with the same members."""
    keys, counts = {}, {}
    for name, members, size in recs:
        u = UNNAMED.search(name)
        if u:
            sig = "%s{%s}" % (Path(u.group(1)).name, ",".join(m[2] for m in members))
            n = counts.get(sig, 0)
            counts[sig] = n + 1
            key = "unnamed#%d@%s" % (n, sig)
        else:
            key = name
        keys[key] = (members, size)
    return keys


def dump(args, path):
    r = subprocess.run(["clang"] + args + DUMP + [path], cwd=ROOT, capture_output=True, text=True)
    return r.stdout


def compare(src):
    ds = keyed(records(dump(DS_FLAGS, src)))
    host = keyed(records(dump(HOST_CFLAGS, str(GEN / "rewritten" / src))))
    diffs = []
    for key, (dm, dsize) in ds.items():
        if key not in host:
            diffs.append((src, key, "missing on the host"))
            continue
        hm, hsize = host[key]
        if [m[2] for m in dm] != [m[2] for m in hm]:
            diffs.append((src, key, "members differ: %s vs %s" % ([m[2] for m in dm], [m[2] for m in hm])))
            continue
        if dsize != hsize:
            diffs.append((src, key, "size %d on the DS, %d on the host" % (dsize, hsize)))
        for d, h in zip(dm, hm):
            if d[:2] != h[:2]:
                diffs.append((src, key, "%s at %d%s on the DS, %d%s on the host" % (
                    d[2], d[0], ":" + d[1] if d[1] else "", h[0], ":" + h[1] if h[1] else "")))
    return src, len(ds), diffs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--module")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    srcs = [s for m in load_modules() if not a.module or m.name == a.module for s in m.sources if s.endswith(".c")]
    with ThreadPoolExecutor(a.j) as ex:
        results = list(ex.map(compare, srcs))
    n = sum(r[1] for r in results)
    diffs = [d for r in results for d in r[2]]
    seen = {}
    for src, key, what in diffs:
        seen.setdefault((key, what), []).append(src)
    with open(ROOT / "build" / "native" / "layouts.txt", "w") as f:
        for (key, what), files in sorted(seen.items()):
            f.write("%s\t%s\t%d\t%s\n" % (key, what, len(files), files[0]))
    print("%d sources, %d record layouts compared, %d distinct differences (%d with repeats)"
          % (len(srcs), n, len(seen), len(diffs)))
    if a.v:
        for (key, what), files in sorted(seen.items())[:60]:
            print("  %s: %s (%d files, e.g. %s)" % (key, what, len(files), files[0]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
