#!/bin/sh
# Check port/kit/inventory.tsv against the game's code: every file path
# named by a string literal under src/ has exactly one row (the longest
# matching prefix), every row matches a path, and each "kit" or "part" row's
# source file mentions its token. Needs no ROM.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
py=${PYTHON:-python3}
"$py" -B - <<'EOF'
import glob, re, sys

TOPS = "auction|battle|char|effect|event|map|master|menu|sound|strm|system|worldmap"
lit = re.compile(r'"((?:%s)/[^"\\ ]*)' % TOPS)
paths = set()
for f in glob.glob("src/**/*.c", recursive=True) + glob.glob("src/**/*.s", recursive=True):
    with open(f, errors="replace") as fh:
        for m in lit.finditer(fh.read()):
            paths.add(m.group(1))
rows = []
checks = failures = 0
def check(ok, msg):
    global checks, failures
    checks += 1
    if not ok:
        failures += 1
        print("FAIL " + msg)
for n, line in enumerate(open("port/kit/inventory.tsv"), 1):
    if line.startswith("#") or not line.strip():
        continue
    c = line.rstrip("\n").split("\t")
    check(len(c) == 5 and c[0] in ("kit", "part", "none", "open") and c[4], "inventory.tsv:%d: bad row" % n)
    if len(c) == 5:
        rows.append(c)
check(len(paths) > 100, "only %d paths found under src/" % len(paths))
used = set()
for p in sorted(paths):
    hit = [r for r in rows if p.startswith(r[1])]
    check(hit, "no row for %s" % p)
    if hit:
        used.add(max(hit, key=lambda r: len(r[1]))[1])
for r in rows:
    check(r[1] in used, "row %s matches no path in src/" % r[1])
    if r[0] in ("kit", "part"):
        try:
            text = open(r[2]).read()
        except OSError:
            text = ""
        check(r[3] in text, "%s: %s does not mention %s" % (r[1], r[2], r[3]))
    else:
        check(r[2] == "-" and r[3] == "-", "%s: a %s row names no source" % (r[1], r[0]))
count = {}
for r in rows:
    count[r[0]] = count.get(r[0], 0) + 1
print("paths %d; rows: %s" % (len(paths), ", ".join("%s %d" % (k, count[k]) for k in sorted(count))))
print("kit_inventory_test: %d checks, %d failures" % (checks, failures))
sys.exit(1 if failures else 0)
EOF
