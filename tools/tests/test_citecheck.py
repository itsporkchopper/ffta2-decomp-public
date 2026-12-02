"""citecheck.py on a small synthetic tree."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import citecheck  # noqa: E402


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


class CiteCheck(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = self.tmp.name
        write(os.path.join(self.root, "src/main/Foo_Bar.c"), "a\nb\nc\nd\n")
        write(os.path.join(self.root, "src/ov001/Baz_Qux.c"), "x\ny\n")
        write(os.path.join(self.root, "include/foo.h"), "h\n")
        self.doc = os.path.join(self.root, "docs/formats/t.md")

    def tearDown(self):
        self.tmp.cleanup()

    def stale(self, text):
        write(self.doc, text)
        return [(c, why) for _, c, why in citecheck.check([self.doc], self.root)]

    def test_good_citations(self):
        self.assertEqual(self.stale(
            "see Foo_Bar.c:2-4 and src/ov001/Baz_Qux.c:1, :2, "
            "Bar.c:3 (tail of Foo_Bar.c), include/foo.h and stdio.h\n"), [])

    def test_missing_source(self):
        got = self.stale("in Gone_Away.c:3\n")
        self.assertEqual(len(got), 1)
        self.assertIn("no such source", got[0][1])

    def test_line_outside(self):
        got = self.stale("src/main/Foo_Bar.c:3-9\n")
        self.assertEqual(len(got), 1)
        self.assertIn("outside", got[0][1])

    def test_extra_ranges_checked(self):
        got = self.stale("Baz_Qux.c:1, :7\n")
        self.assertEqual(len(got), 1)

    def test_prose_names_ignored(self):
        self.assertEqual(self.stale("the generated tables.c and drv.c files\n"), [])

    def test_continuations_reported_within_a_cell(self):
        write(self.doc, "read at Foo_Bar.c:2, stored :9 | :99 |\n")
        got = [c for _, c, _ in citecheck.check_continuations([self.doc], self.root)]
        self.assertEqual(got, ["Foo_Bar.c:2 ... :9"])
        # a continuation is never a stale citation of the default check
        self.assertEqual(self.stale("read at Foo_Bar.c:2, stored :9\n"), [])

    def test_remap_follows_renames(self):
        old = "int f(int a)\n{\n    return a + 1;\n}\n"
        new = "#include \"x.h\"\n\nint f(int value)\n{\n    return value + 1;\n}\n"
        m = citecheck.remap(old, new)
        self.assertEqual(m[1], 3)
        self.assertEqual(m[3], 5)

    def test_remap_pairs_retyped_lines_by_position(self):
        # A same-size block of retyped lines: the second old line resembles
        # both new lines; pairing must keep each line in its own place.
        old = "f()\n{\n    x = a;\n    y = Get(-1);\n}\n"
        new = "f()\n{\n    total = Get(-1);\n    y2 = Get(-1);\n}\n"
        m = citecheck.remap(old, new)
        self.assertEqual(m[3], 3)
        self.assertEqual(m[4], 4)

    def test_new_home_follows_grouped_source(self):
        old = "void Foo_A(void)\n{\n}\nvoid Foo_B(int x)\n{\n}\n"
        write(os.path.join(self.root, "src/main/FooRuntime.c"),
              "void Foo_Z(void)\n{\n}\n" + old)
        idx = citecheck.index_sources(self.root)
        self.assertEqual(citecheck.new_home(self.root, "src/main/FooGroup.c", old, idx),
                         "src/main/FooRuntime.c")
        self.assertIsNone(citecheck.new_home(self.root, "src/main/BarGroup.c",
                                             "void Bar_A(void)\n{\n}\n", idx))


class StrictFixByPosition(unittest.TestCase):
    """--strict --fix must edit each citation where it stands: a citation
    that is a prefix of another (Foo_Bar.c:5 and Foo_Bar.c:5-6) must not
    rewrite the longer one."""

    def test_prefix_citations_keep_their_own_ranges(self):
        import subprocess
        with tempfile.TemporaryDirectory() as root:
            def git(*a):
                subprocess.run(["git", "-C", root] + list(a), check=True,
                               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            src = os.path.join(root, "src/main/Foo_Bar.c")
            doc = os.path.join(root, "docs/formats/t.md")
            lines = ["int line%d;" % i for i in range(1, 11)]
            write(src, "\n".join(lines) + "\n")
            # after the first fix the text holds Foo_Bar.c:6 twice; a text
            # replace then rewrites the wrong one
            write(doc, "see Foo_Bar.c:5 and Foo_Bar.c:6\n")
            git("init", "-q")
            git("-c", "user.email=t@t", "-c", "user.name=t", "add", "-A")
            git("-c", "user.email=t@t", "-c", "user.name=t", "commit", "-q", "-m", "base")
            write(src, "#include \"x.h\"\n" + "\n".join(lines) + "\n")
            citecheck.main(["--root", root, "--strict", "--fix", doc])
            with open(doc) as f:
                self.assertEqual(f.read(), "see Foo_Bar.c:6 and Foo_Bar.c:7\n")


class CommaContinuations(unittest.TestCase):
    """Foo_Bar.c:4,31 cites two lines: the second must be checked too, and
    --strict --fix must move both and keep the comma spelling."""

    def test_comma_line_out_of_range_is_stale(self):
        with tempfile.TemporaryDirectory() as root:
            write(os.path.join(root, "src/main/Foo_Bar.c"), "int a;\n" * 10)
            doc = os.path.join(root, "docs/formats/t.md")
            write(doc, "see Foo_Bar.c:4,31\n")
            bad = list(citecheck.check([doc], root))
            self.assertEqual([c for _, c, _ in bad], ["Foo_Bar.c:4,31"])

    def test_strict_fix_moves_comma_lines(self):
        import subprocess
        with tempfile.TemporaryDirectory() as root:
            def git(*a):
                subprocess.run(["git", "-C", root, "-c", "user.email=t@t", "-c", "user.name=t"] + list(a),
                               check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            src = os.path.join(root, "src/main/Foo_Bar.c")
            doc = os.path.join(root, "docs/formats/t.md")
            lines = ["int line%d;" % i for i in range(1, 11)]
            write(src, "\n".join(lines) + "\n")
            write(doc, "see Foo_Bar.c:4,7-8\n")
            git("init", "-q")
            git("add", "-A")
            git("commit", "-q", "-m", "base")
            write(src, "#include \"x.h\"\n" + "\n".join(lines) + "\n")
            citecheck.main(["--root", root, "--strict", "--fix", doc])
            with open(doc) as f:
                self.assertEqual(f.read(), "see Foo_Bar.c:5,8-9\n")


class AcceptedFindings(unittest.TestCase):
    """--accept silences a strict 'cited lines changed' finding only while
    the cited lines stay as they were when it was accepted."""

    def test_accept_then_change(self):
        import io, contextlib, subprocess
        with tempfile.TemporaryDirectory() as root:
            def git(*a):
                subprocess.run(["git", "-C", root, "-c", "user.email=t@t", "-c", "user.name=t"] + list(a),
                               check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            src = os.path.join(root, "src/main/Foo_Bar.c")
            doc = os.path.join(root, "docs/formats/t.md")
            write(src, "int a;\nint b;\nint c;\n")
            write(doc, "see Foo_Bar.c:2\n")
            git("init", "-q")
            git("add", "-A")
            git("commit", "-q", "-m", "base")
            write(src, "int a;\nvoid Foo_Bar(void) { gQ = 7; }\nint c;\n")

            def drifted():
                return [c for _, c, n, _, _ in citecheck.drift([doc], root) if n is None]
            self.assertEqual(drifted(), ["Foo_Bar.c:2"])
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(citecheck.main(["--root", root, "--accept", "docs/formats/t.md|Foo_Bar.c:2"]), 0)
            self.assertEqual(drifted(), [])
            write(src, "int a;\nstatic u8 sTable[12] = {0};\nint c;\n")
            self.assertEqual(drifted(), ["Foo_Bar.c:2"])


class UncommittedLine(unittest.TestCase):
    """A doc line with an uncommitted edit (one citation fixed by hand or by
    --fix) still has its other citations checked against the commit that
    wrote the line; a citation the edit changed is left alone."""

    def setUp(self):
        import subprocess
        self.tmp = tempfile.TemporaryDirectory()
        root = self.root = self.tmp.name
        def git(*a):
            subprocess.run(["git", "-C", root, "-c", "user.email=t@t", "-c", "user.name=t"] + list(a),
                           check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        lines = ["int line%d = %d;" % (i, i) for i in range(1, 21)]
        write(os.path.join(root, "src/main/Foo_Bar.c"), "\n".join(lines) + "\n")
        write(os.path.join(root, "src/main/Old_Name.c"), "int a;\nint b;\nint c;\nint d;\nint e;\n")
        self.doc = os.path.join(root, "docs/formats/t.md")
        write(self.doc, "see Old_Name.c:5 and Foo_Bar.c:9\n")
        git("init", "-q")
        git("add", "-A")
        git("commit", "-q", "-m", "base")
        git("mv", "src/main/Old_Name.c", "src/main/New_Name.c")
        write(os.path.join(root, "src/main/Foo_Bar.c"), "#include \"x.h\"\n" + "\n".join(lines) + "\n")
        git("commit", "-q", "-a", "-m", "rename and shift")

    def tearDown(self):
        self.tmp.cleanup()

    def run_fix(self):
        import io, contextlib
        with contextlib.redirect_stdout(io.StringIO()):
            citecheck.main(["--root", self.root, "--strict", "--fix", self.doc])
        with open(self.doc) as f:
            return f.read()

    def test_other_citation_still_checked(self):
        write(self.doc, "see New_Name.c:5 and Foo_Bar.c:9\n")
        self.assertEqual(self.run_fix(), "see New_Name.c:5 and Foo_Bar.c:10\n")

    def test_hand_repointed_citation_not_shifted_again(self):
        write(self.doc, "see New_Name.c:5 and Foo_Bar.c:10\n")
        self.assertEqual(self.run_fix(), "see New_Name.c:5 and Foo_Bar.c:10\n")


if __name__ == "__main__":
    unittest.main()
