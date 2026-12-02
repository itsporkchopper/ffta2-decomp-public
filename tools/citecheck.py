#!/usr/bin/env python3
"""Check that source citations in the format, mechanics and research docs,
the shared headers (include/*.h) and the tools (tools/*.py) still point at
real sources.

    citecheck.py [--root DIR] [DOC...]

A citation is a source file name with an optional line or line range,
written `src/MODULE/NAME.c:12`, `NAME.c:12-20`, `NAME.c:12, :30-34` or
`NAME.c:12,30`
(also `.thumb.c`, `.s` and `include/*.h`). A bare `NAME.c` must name a
file under src/ (or be the tail after a module prefix: `PlayFile.c` for
`AudioStream_PlayFile.c`); a `src/...` path must exist; every cited line
must be inside the file. Exit 1 and a list when any citation is stale.

Default documents: docs/formats/*.md, docs/mechanics/*.md,
docs/research/*.md, include/*.h (field comments cite their readers) and
tools/*.py. The check
reads files only; it does not prove that a line still holds what the doc
says (a moved line inside an existing file passes), so authors moving a
source still update the docs that cite it.

`--strict` (about a minute; not run by selftest) also compares each cited
range with the source as of the commit that last changed the citing doc
line (`git blame`) and reports ranges that moved inside their file, which
`--fix` then repoints. A range whose lines cannot be paired (heavily
retyped or renamed code, below a 0.5 line similarity) is reported as
"changed" for a person to check: on 2026-11-28 ten such reports were all
still correct, so read the lines before editing.
"""
from __future__ import annotations

import argparse
import difflib
import hashlib
import glob
import os
import re
import sys


CITE = re.compile(
    r"(?<![A-Za-z0-9_./*-])"
    r"((?:src/[A-Za-z0-9_]+/|include/)?[A-Za-z0-9_]+(?:\.thumb)?\.(?:c|s|h))"
    r"(?![A-Za-z0-9_.])"
    r"((?::\d+(?:-\d+)?)(?:,\s*:\d+(?:-\d+)?|,\d+(?:-\d+)?(?![\w.]))*)?")
# One line or range of a citation: the first after ":", the rest after
# ", :" or "," (Foo.c:12, :30-34 and Foo.c:12,30-34 both cite two places).
LINES = re.compile(r"(?:[:,]\s*:?)(\d+)(?:-(\d+))?")
_LINES_SPELLED = re.compile(r"([:,]\s*:?)(\d+)(?:-(\d+))?")


def relines(lines, mp):
    """The citation's lines through the old->new map mp, keeping its own
    separators, or None when a line or range does not map whole."""
    ok = [True]

    def one(m):
        a = int(m.group(2))
        b = int(m.group(3) or a)
        na, nb = mp.get(a), mp.get(b)
        if not na or not nb or nb - na != b - a:
            ok[0] = False
            return m.group(0)
        return m.group(1) + str(na) + ("-%d" % nb if m.group(3) else "")

    out = _LINES_SPELLED.sub(one, lines)
    return out if ok[0] else None


def default_docs(root):
    docs = sorted(glob.glob(os.path.join(root, "docs", "formats", "*.md")))
    docs += sorted(glob.glob(os.path.join(root, "docs", "mechanics", "*.md")))
    docs += sorted(glob.glob(os.path.join(root, "docs", "research", "*.md")))
    # Shared headers cite their readers in field comments.
    docs += sorted(glob.glob(os.path.join(root, "include", "*.h")))
    # Tools cite the code their formats come from in docstrings and comments.
    docs += sorted(p for p in glob.glob(os.path.join(root, "tools", "*.py"))
                   if os.path.basename(p) != "citecheck.py")
    return docs


def index_sources(root):
    """basename -> [relative paths] for src/ and include/."""
    idx = {}
    for top in ("src", "include"):
        for p in glob.glob(os.path.join(root, top, "**", "*.*"), recursive=True):
            if p.endswith((".c", ".s", ".h")):
                idx.setdefault(os.path.basename(p), []).append(os.path.relpath(p, root))
    return idx


def resolve(path, root, idx, cache):
    """The relative source path a citation names, or None."""
    if path.startswith(("src/", "include/")):
        return path if os.path.exists(os.path.join(root, path)) else None
    if path in idx:
        return idx[path][0] if len(idx[path]) == 1 else None
    if path not in cache:
        tail = "_" + path
        hits = [p for b, ps in idx.items() if b.endswith(tail) for p in ps]
        cache[path] = hits[0] if len(hits) == 1 else None
    return cache[path]


def line_count(rel, root, cache):
    if rel not in cache:
        with open(os.path.join(root, rel), "rb") as f:
            cache[rel] = f.read().count(b"\n") + 1
    return cache[rel]


CONT = re.compile(r"(?<=[\s(`])(:\d+(?:-\d+)?)(?![\w.:])")


def continuations(text, matches, k):
    """Line tokens written apart from citation k later on its own line
    ("stored :91-93", "cleared at :530"): they cite the same file."""
    m = matches[k]
    end = text.find("\n", m.end())
    end = len(text) if end < 0 else end
    cell = text.find("|", m.end(), end)
    if cell >= 0:
        end = cell
    if k + 1 < len(matches):
        end = min(end, matches[k + 1].start())
    return [(c.start(1), c.group(1)) for c in CONT.finditer(text, m.end(), end)]


def check_continuations(docs, root):
    """Yield (doc, citation, reason) for continuation tokens outside their
    file. Report only: a bare ':N' may belong to another name in the
    sentence (a function named in prose), so a person reads each one."""
    idx = index_sources(root)
    rcache, lcache = {}, {}
    for doc in docs:
        with open(doc, encoding="utf-8") as f:
            text = f.read()
        matches = list(CITE.finditer(text))
        for k, m in enumerate(matches):
            if not m.group(2):
                continue
            rel = resolve(m.group(1), root, idx, rcache)
            if rel is None:
                continue
            n = line_count(rel, root, lcache)
            for _pos, tok in continuations(text, matches, k):
                lm = LINES.match(tok)
                a, b = int(lm.group(1)), int(lm.group(2) or lm.group(1))
                if not (1 <= a <= b <= n):
                    yield doc, "%s ... %s" % (m.group(0), tok), "line %s outside %s (%d lines)" % (tok, rel, n)


def check(docs, root):
    """Yield (doc, citation, reason) for every stale citation."""
    idx = index_sources(root)
    rcache, lcache = {}, {}
    for doc in docs:
        with open(doc, encoding="utf-8") as f:
            text = f.read()
        for m in CITE.finditer(text):
            path, lines = m.group(1), m.group(2)
            base = os.path.basename(path)
            if not path.startswith(("src/", "include/")) and base.endswith(".h"):
                continue  # system or SDK headers named in prose
            if not path.startswith(("src/", "include/")) and not lines:
                # A bare name without a line is prose ("the .c file"); check
                # it only when it looks like one of our sources.
                if not re.match(r"[A-Z][A-Za-z0-9]*_[A-Za-z0-9_]+\.", base):
                    continue
            rel = resolve(path, root, idx, rcache)
            if rel is None:
                yield doc, m.group(0), "no such source (or ambiguous)"
                continue
            if lines:
                n = line_count(rel, root, lcache)
                for lm in LINES.finditer(lines):
                    a = int(lm.group(1))
                    b = int(lm.group(2) or a)
                    if not (1 <= a <= b <= n):
                        yield doc, m.group(0), "line %s outside %s (%d lines)" % (lm.group(0), rel, n)


def git(root, *args):
    import subprocess
    r = subprocess.run(["git", "-C", root] + list(args), stdout=subprocess.PIPE,
                       stderr=subprocess.DEVNULL)
    return r.stdout.decode("utf-8", "replace") if r.returncode == 0 else None


def old_source(root, rev, path):
    """(relative path, text) of the cited source as of revision rev."""
    if path.startswith(("src/", "include/")):
        t = git(root, "show", "%s:%s" % (rev, path))
        return (path, t) if t is not None else (None, None)
    names = git(root, "ls-tree", "-r", "--name-only", rev, "src", "include") or ""
    hits = [p for p in names.split() if os.path.basename(p) == path]
    if not hits:
        hits = [p for p in names.split() if os.path.basename(p).endswith("_" + path)]
    if len(hits) != 1:
        return None, None
    return hits[0], git(root, "show", "%s:%s" % (rev, hits[0]))


DEFN = r"^[A-Za-z_][^;(]*\b%s\s*\([^;]*$"


DEFINED = re.compile(r"^[A-Za-z_][^;(\n]*?\b([A-Za-z_]\w*)\s*\([^;\n]*$", re.M)


def new_home(root, old_path, old_text, idx):
    """Where the cited code lives now: the same path, the source that now
    defines the function the old file was named after, or, for an old
    grouped source, the one current source that defines the most of the
    functions the old file defined (at least half of them)."""
    if os.path.exists(os.path.join(root, old_path)):
        return old_path
    texts = {}
    for ps in idx.values():
        for p in ps:
            if p.endswith(".c"):
                with open(os.path.join(root, p), encoding="utf-8", errors="replace") as f:
                    texts[p] = f.read()
    func = os.path.basename(old_path).split(".")[0]
    pat = re.compile(DEFN % re.escape(func), re.M)
    hits = [p for p, t in texts.items() if pat.search(t)]
    if len(hits) == 1:
        return hits[0]
    if hits:
        return None
    olds = {m.group(1) for m in DEFINED.finditer(old_text or "")}
    if not olds:
        return None
    counts = {}
    for p, t in texts.items():
        n = len(olds & {m.group(1) for m in DEFINED.finditer(t)})
        if n:
            counts[p] = n
    if not counts:
        return None
    best = max(counts.values())
    tops = [p for p, n in counts.items() if n == best]
    return tops[0] if len(tops) == 1 and 2 * best >= len(olds) else None


def remap(old_text, new_text):
    """old line number -> new line number for lines difflib matches."""
    import difflib
    a, b = old_text.split("\n"), new_text.split("\n")
    m = {}
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                m[i1 + k + 1] = j1 + k + 1
        elif tag == "replace":
            if i2 - i1 == j2 - j1:
                # A block replaced by one of the same size is a line-for-line
                # edit (renamed locals, typed fields): pair by position, so
                # near-identical neighbours (two copies of one call) keep their
                # order, as long as the two lines still look alike.
                for k in range(i2 - i1):
                    if difflib.SequenceMatcher(None, a[i1 + k], b[j1 + k]).ratio() >= 0.3:
                        m[i1 + k + 1] = j1 + k + 1
                continue
            # Edited lines next to inserted or removed ones: pair each old
            # line, in order, with the most alike new line still ahead of the
            # previous pairing; among near ties prefer the same relative place.
            j = j1
            for i in range(i1, i2):
                best, best_s = None, None
                for jj in range(j, j2):
                    r = difflib.SequenceMatcher(None, a[i], b[jj]).ratio()
                    if r < 0.5:
                        continue
                    s = r - 0.02 * abs((jj - j1) - (i - i1))
                    if best_s is None or s > best_s:
                        best, best_s = jj, s
                if best is not None:
                    m[i + 1] = best + 1
                    j = best + 1
    return m


def fix(docs, root):
    """Rewrite stale citations in place when the cited lines can be found in
    the current sources unchanged; return the citations left stale."""
    idx = index_sources(root)
    left = []
    for doc in docs:
        bad = [c for d, c, _ in check([doc], root)]
        if not bad:
            continue
        rel_doc = os.path.relpath(doc, root)
        with open(doc, encoding="utf-8") as f:
            text = f.read()
        bad = set(bad)
        edits = []  # (start, end, replacement): edit by position, never by
        # text, so a citation that is a prefix of another stays untouched
        for m in CITE.finditer(text):
            cite = m.group(0)
            if cite not in bad:
                continue
            path, lines = m.group(1), m.group(2) or ""
            # The citation was true when its doc line was written: compare
            # against the sources of the commit that last changed that line.
            lineno = text[:m.start()].count("\n") + 1
            blame = git(root, "blame", "--porcelain", "-L", "%d,%d" % (lineno, lineno), "--", rel_doc) or ""
            rev = blame.split(" ", 1)[0] if blame else ""
            if rev and set(rev) == {"0"}:
                rev = "HEAD"  # uncommitted line
            op, otext = old_source(root, rev, path) if rev else (None, None)
            np = new_home(root, op, otext, idx) if op else None
            if not np:
                left.append((doc, cite))
                continue
            with open(os.path.join(root, np), encoding="utf-8", errors="replace") as f:
                ntext = f.read()
            mp = remap(otext, ntext)
            spelled = relines(lines, mp)
            if spelled is None:
                left.append((doc, cite))
                continue
            new = (np if path.startswith(("src/", "include/")) else os.path.basename(np)) + spelled
            edits.append((m.start(), m.end(), new))
        for start, end, new in reversed(edits):
            text = text[:start] + new + text[end:]
        with open(doc, "w", encoding="utf-8") as f:
            f.write(text)
    return left


def blame_revs(root, rel_doc):
    """doc line number -> commit that last changed it (HEAD for uncommitted)."""
    out = git(root, "blame", "--porcelain", "--", rel_doc) or ""
    revs = {}
    for line in out.split("\n"):
        parts = line.split(" ")
        if len(parts) >= 3 and len(parts[0]) == 40 and parts[1].isdigit() and parts[2].isdigit():
            revs[int(parts[2])] = "HEAD" if set(parts[0]) == {"0"} else parts[0]
    return revs


def committed_lines(root, rel_doc, text):
    """For each doc line with uncommitted edits, the committed line it came
    from: {working line number: (committed text, commit that wrote it)}.
    Lines pair up through a line diff of HEAD's copy and the working copy;
    a changed block pairs line by line when both sides have the same length."""
    head = git(root, "show", "HEAD:" + rel_doc)
    if head is None:
        return {}
    revs = {}
    for line in (git(root, "blame", "--porcelain", "HEAD", "--", rel_doc) or "").split("\n"):
        parts = line.split(" ")
        if len(parts) >= 3 and len(parts[0]) == 40 and parts[1].isdigit() and parts[2].isdigit():
            revs[int(parts[2])] = parts[0]
    old, new = head.split("\n"), text.split("\n")
    out = {}
    sm = difflib.SequenceMatcher(None, old, new, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "replace" and i2 - i1 == j2 - j1:
            for k in range(i2 - i1):
                if i1 + k + 1 in revs:
                    out[j1 + k + 1] = (old[i1 + k], revs[i1 + k + 1])
    return out


ACCEPTED = os.path.join("tools", "citecheck_accepted.tsv")


def cited_text(text, lines):
    """The cited lines of TEXT (a citation's ':12,30-34' part), joined."""
    src = text.split("\n")
    out = []
    for lm in LINES.finditer(lines):
        a = int(lm.group(1))
        b = int(lm.group(2) or a)
        out.extend(src[a - 1:b])
    return "\n".join(out)


def accepted(root):
    """{(doc, cite): sha1 of the cited lines} recorded by --accept: a strict
    'changed' finding someone checked by hand. It stays quiet only while the
    cited lines are byte-identical to what was checked."""
    got = {}
    path = os.path.join(root, ACCEPTED)
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            for line in f:
                parts = line.rstrip("\n").split("\t")
                if len(parts) == 3 and not line.startswith("#"):
                    got[(parts[0], parts[1])] = parts[2]
    return got


def drift(docs, root):
    """Citations that still resolve but whose cited lines moved inside the
    file since the doc line was written. Yield (doc, cite, replacement or
    None). The base is the commit that last changed the doc line, so a line
    edited later for another reason is compared with that later commit."""
    idx = index_sources(root)
    rcache, ocache, ncache = {}, {}, {}
    ok = accepted(root)
    for doc in docs:
        rel_doc = os.path.relpath(doc, root)
        revs = blame_revs(root, rel_doc)
        with open(doc, encoding="utf-8") as f:
            text = f.read()
        pending = None
        for m in CITE.finditer(text):
            path, lines = m.group(1), m.group(2)
            if not lines:
                continue
            cur = resolve(path, root, idx, rcache)
            lineno = text[:m.start()].count("\n") + 1
            rev = revs.get(lineno)
            if rev == "HEAD":
                # An uncommitted edit (often another citation on the line
                # fixed by hand or by --fix): a citation the edit left as it
                # was is dated by the committed line; an edited one is skipped.
                if pending is None:
                    pending = committed_lines(root, rel_doc, text)
                old_line, rev = pending.get(lineno, ("", None))
                if m.group(0) not in old_line:
                    continue
            if cur is None or rev is None:
                continue
            key = (rev, path)
            if key not in ocache:
                ocache[key] = old_source(root, rev, path)
            op, otext = ocache[key]
            if otext is None or op != cur:
                continue  # moved files are the stale check's job
            if cur not in ncache:
                with open(os.path.join(root, cur), encoding="utf-8", errors="replace") as f:
                    ncache[cur] = f.read()
            ntext = ncache[cur]
            if otext == ntext:
                continue
            mp = remap(otext, ntext)
            spelled = relines(lines, mp)
            if spelled is None:
                digest = hashlib.sha1(cited_text(ntext, lines).encode("utf-8")).hexdigest()
                if ok.get((rel_doc, m.group(0))) == digest:
                    continue
                yield doc, m.group(0), None, m.start(), m.end()
            elif spelled != lines:
                yield doc, m.group(0), path + spelled, m.start(), m.end()


def accept(root, items):
    """Append DOC|CITE items to the accepted list with their cited lines' hash."""
    idx = index_sources(root)
    rcache = {}
    rows = []
    for item in items:
        doc, _, cite = item.partition("|")
        m = CITE.fullmatch(cite)
        if not m or not m.group(2):
            print("%s: not a citation with lines" % item)
            return 1
        with open(os.path.join(root, doc), encoding="utf-8") as f:
            if cite not in f.read():
                print("%s: %s: not in that document" % (doc, cite))
                return 1
        cur = resolve(m.group(1), root, idx, rcache)
        if cur is None:
            print("%s: %s: no such source" % (doc, cite))
            return 1
        with open(os.path.join(root, cur), encoding="utf-8", errors="replace") as f:
            ntext = f.read()
        rows.append("%s\t%s\t%s\n" % (doc, cite, hashlib.sha1(cited_text(ntext, m.group(2)).encode("utf-8")).hexdigest()))
    path = os.path.join(root, ACCEPTED)
    if not os.path.isdir(os.path.dirname(path)):
        os.makedirs(os.path.dirname(path))
    new = not os.path.exists(path)
    with open(path, "a", encoding="utf-8") as f:
        if new:
            f.write("# citecheck --strict findings checked by hand: doc, citation, sha1 of the cited lines\n")
        f.writelines(rows)
    print("%d accepted" % len(rows))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--root", default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ap.add_argument("--fix", action="store_true",
                    help="repoint stale citations whose lines are unchanged in the current sources "
                         "(compares with each doc's last commit)")
    ap.add_argument("--strict", action="store_true",
                    help="also report citations whose lines moved inside a file since the doc "
                         "line was written (git blame); with --fix, repoint them")
    ap.add_argument("--continuations", action="store_true",
                    help="also report bare ':N' tokens after a citation on the same line (same table "
                         "cell) that fall outside the cited file; report only, never an error")
    ap.add_argument("--accept", action="append", default=[], metavar="DOC|CITE",
                    help="record a --strict 'cited lines changed' finding as checked by hand "
                         "(DOC relative to the root, CITE as printed); it is reported again "
                         "if the cited lines change")
    ap.add_argument("docs", nargs="*")
    args = ap.parse_args(argv)
    if args.accept:
        return accept(args.root, args.accept)
    docs = args.docs or default_docs(args.root)
    if args.fix:
        for doc, cite in fix(docs, args.root):
            print("%s: %s: not fixed" % (os.path.relpath(doc, args.root), cite))
    bad = list(check(docs, args.root))
    for doc, cite, why in bad:
        print("%s: %s: %s" % (os.path.relpath(doc, args.root), cite, why))
    if args.continuations:
        for doc, cite, why in check_continuations(docs, args.root):
            print("%s: %s: %s (continuation; check by hand)" % (os.path.relpath(doc, args.root), cite, why))
    moved = 0
    if args.strict:
        found = list(drift(docs, args.root))
        edits = {}
        for doc, cite, new, start, end in found:
            rel = os.path.relpath(doc, args.root)
            if new is None:
                print("%s: %s: cited lines changed since the doc line was written" % (rel, cite))
            elif args.fix:
                edits.setdefault(doc, []).append((start, end, new))
                print("%s: %s -> %s" % (rel, cite, new))
            else:
                print("%s: %s: moved, now %s" % (rel, cite, new))
        for doc, spans in edits.items():
            # by position, last first: a citation that is a prefix of another
            # (Foo.c:709 and Foo.c:709-715) must not rewrite the other one
            with open(doc, encoding="utf-8") as f:
                t = f.read()
            for start, end, new in sorted(spans, reverse=True):
                t = t[:start] + new + t[end:]
            with open(doc, "w", encoding="utf-8") as f:
                f.write(t)
        moved = sum(1 for _, _, n, _, _ in found if n is None or not args.fix)
        print("%d documents, %d stale citations, %d drifted" % (len(docs), len(bad), moved))
    else:
        print("%d documents, %d stale citations" % (len(docs), len(bad)))
    return 1 if bad or moved else 0


if __name__ == "__main__":
    sys.exit(main())
