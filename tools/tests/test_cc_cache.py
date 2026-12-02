import shlex
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import cc_cache  # noqa: E402

# Stand-in compiler: copies SRC to OUT and counts its runs.
FAKE_CC = """import sys
from pathlib import Path
a = sys.argv[1:]
src, out = Path(a[a.index("-c") + 1]), Path(a[a.index("-o") + 1])
out.write_bytes(b"obj:" + src.read_bytes())
runs = Path(sys.argv[0]).with_suffix(".runs")
runs.write_text(str(int(runs.read_text()) + 1 if runs.exists() else 1))
"""

# This compiler implements quoted include lookup and writes the DOS depfile
# shape emitted by MWCC under Wibo. The object includes bytes of every input.
DEPENDENCY_CC = r"""import re
import sys
from pathlib import Path

args = sys.argv[1:]
source = Path(args[args.index("-c") + 1])
output = Path(args[args.index("-o") + 1])
include = Path(args[args.index("-i") + 1])

def inputs(path):
    yield path.resolve()
    for name in re.findall(r'^#include "([^"]+)"', path.read_text(), re.M):
        for directory in (path.parent, include):
            candidate = directory / name
            if candidate.is_file():
                yield from inputs(candidate)
                break
        else:
            raise FileNotFoundError(name)

def dos(path):
    return ("Z:" + str(path).replace("/", "\\")).replace(" ", "\\ ")

deps = list(dict.fromkeys(inputs(source)))
output.parent.mkdir(parents=True, exist_ok=True)
output.write_bytes(b"".join(path.read_bytes() for path in deps))
with Path(__file__).with_suffix(".runs").open("a") as log:
    log.write(source.name + "\n")
if "-MD" in args:
    output.with_suffix(".d").write_bytes(
        (output.name.replace(" ", "\\ ") + ": " + " \\\r\n  ".join(map(dos, deps)) + "\r\n").encode())
"""


class CcCacheTest(unittest.TestCase):
    def setUp(self):
        self.d = Path(tempfile.mkdtemp())
        self.cc = self.d / "cc.py"
        self.cc.write_text(FAKE_CC)
        (self.d / "inc").mkdir()
        self.hdr = self.d / "inc" / "types.h"
        self.hdr.write_text("typedef int s32;\n")
        self.src = self.d / "f.c"
        self.src.write_text("s32 f;\n")
        self.out = self.d / "f.o"

    def build(self) -> int:
        cmd = [sys.executable, str(self.cc), "-i", str(self.d / "inc"), "-c", str(self.src), "-o", str(self.out)]
        self.assertEqual(cc_cache.main([str(self.d / "cache"), *cmd]), 0)
        runs = self.cc.with_suffix(".runs")
        return int(runs.read_text()) if runs.exists() else 0

    def test_hit_reuses_the_object(self):
        self.assertEqual(self.build(), 1)
        self.out.unlink()
        self.assertEqual(self.build(), 1)
        self.assertEqual(self.out.read_bytes(), b"obj:s32 f;\n")

    def test_source_or_header_change_recompiles(self):
        self.build()
        self.src.write_text("s32 g;\n")
        self.assertEqual(self.build(), 2)
        self.assertEqual(self.out.read_bytes(), b"obj:s32 g;\n")
        self.hdr.write_text("typedef long s32;\n")
        self.assertEqual(self.build(), 3)


class DependencyCacheTest(unittest.TestCase):
    script = Path(cc_cache.__file__).resolve()

    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="mwcc cache ")
        self.addCleanup(temp.cleanup)
        self.base = Path(temp.name)
        self.root = self.base / "first checkout"
        self.root.mkdir()
        self.cc = self.base / "fake cc.py"
        self.cc.write_text(DEPENDENCY_CC)
        self.cache = self.base / "shared cache"
        self.put("include/used #$.h", '#include "nested.inc"\n')
        self.put("include/nested.inc", "typedef int Value;\n")
        self.put("include/other.h", "typedef int Other;\n")
        self.put("src/a.c", '#include "used #$.h"\nValue value;\n')
        self.put("src/b.c", '#include "other.h"\nOther other;\n')

    def put(self, name, content):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content)

    def command(self, *args):
        return subprocess.run(args, cwd=self.root, check=True, text=True, capture_output=True)

    def compile(self, source, out):
        self.command(sys.executable, str(self.script), "--write-namespace", "build/namespace")
        self.command(sys.executable, str(self.script), "--compile", "build/namespace", str(self.cache),
                     sys.executable, str(self.cc), "-i", "include", "-c", source, "-o", out)

    def compiled(self):
        log = self.cc.with_suffix(".runs")
        runs = log.read_text().splitlines() if log.exists() else []
        log.unlink(missing_ok=True)
        return sorted(runs)

    def test_exact_dependencies_and_cross_checkout_hit(self):
        self.compile("src/a.c", "build/first.o")
        self.assertEqual(self.compiled(), ["a.c"])
        self.put("include/other.h", "typedef short Other;\n")
        self.compile("src/a.c", "build/second.o")
        self.assertEqual(self.compiled(), [])

        new_root = self.base / "second checkout"
        shutil.copytree(self.root, new_root, ignore=shutil.ignore_patterns("build"))
        self.root = new_root
        self.put("include/future.inc", "/* unused in this checkout */\n")
        self.compile("src/a.c", "build/restored object.o")
        self.assertEqual(self.compiled(), [])
        self.assertEqual((self.root / "build/restored object.o.d").read_text(),
                         "build/restored\\ object.o: include/nested.inc include/used\\ \\#$$.h src/a.c\n")
        self.put("include/nested.inc", "typedef long Value;\n")
        self.compile("src/a.c", "build/restored object.o")
        self.assertEqual(self.compiled(), ["a.c"])
        self.assertIn(b"typedef long Value;", (self.root / "build/restored object.o").read_bytes())

    @unittest.skipUnless(shutil.which("ninja"), "Ninja is needed for incremental graph checks")
    def test_ninja_tracks_transitive_edits_and_include_shadowing_without_cache(self):
        wrapper = shlex.join([sys.executable, str(self.script)])
        compiler = shlex.join([sys.executable, str(self.cc), "-i", "include"])
        self.put("build.ninja", f"""rule namespace
  command = {wrapper} --write-namespace $out
  restat = 1
rule mwcc
  command = {wrapper} --compile build/namespace '' {compiler} -c $in -o $out
  depfile = $out.d
  deps = gcc
build build/mwcc-always: phony
build build/namespace build/include-inventory: namespace build/mwcc-always
build build/a.o: mwcc src/a.c | build/namespace
build build/b.o: mwcc src/b.c | build/namespace
default build/a.o build/b.o
""")
        self.command("ninja")
        self.assertEqual(self.compiled(), ["a.c", "b.c"])
        self.command("ninja")
        self.assertEqual(self.compiled(), [])
        inventory = self.root / "build/include-inventory"
        old_inventory = inventory.read_bytes()
        self.put("include/new_api.h", "/* unused header */\n")
        self.command("ninja")
        self.assertEqual(self.compiled(), [])
        self.assertNotEqual(inventory.read_bytes(), old_inventory)
        self.put("src/b.c", '#include "new_api.h"\nint other;\n')
        self.command("ninja")
        self.assertEqual(self.compiled(), ["b.c"])
        self.put("include/nested.inc", "typedef long Value;\n")
        self.command("ninja")
        self.assertEqual(self.compiled(), ["a.c"])
        self.put("include/used #$.h", '#include "nested.inc"\n#define UPDATED 1\n')
        self.command("ninja")
        self.assertEqual(self.compiled(), ["a.c"])
        self.put("src/used #$.h", "typedef short Value;\n")
        self.command("ninja")
        self.assertEqual(self.compiled(), ["a.c", "b.c"])
        self.assertIn(b"typedef short Value;", (self.root / "build/a.o").read_bytes())
        (self.root / "src/used #$.h").unlink()
        self.command("ninja")
        self.assertEqual(self.compiled(), ["a.c", "b.c"])
        self.assertIn(b"typedef long Value;", (self.root / "build/a.o").read_bytes())

    def test_parent_relative_include_is_not_cached(self):
        self.put("src/nearby.h", "typedef int Value;\n")
        self.put("src/subdir/a.c", '#include "../nearby.h"\nValue value;\n')
        self.compile("src/subdir/a.c", "build/a.o")
        self.compile("src/subdir/a.c", "build/a.o")
        self.assertEqual(self.compiled(), ["a.c", "a.c"])
        self.assertIn("build/mwcc-always", (self.root / "build/a.o.d").read_text())

    def test_unescaped_tab_cannot_select_decoy_dependencies(self):
        self.put("src/a.c", '#include "A\tsrc/copy.h"\nValue value;\n')
        self.put("include/A\tsrc/copy.h", "typedef int Value;\n")
        self.put("include/A", "/* decoy */\n")
        self.put("src/copy.h", "/* another decoy */\n")
        self.compile("src/a.c", "build/a.o")
        self.put("include/A\tsrc/copy.h", "typedef long Value;\n")
        self.compile("src/a.c", "build/a.o")
        self.assertEqual(self.compiled(), ["a.c", "a.c"])
        self.assertIn(b"typedef long Value;", (self.root / "build/a.o").read_bytes())
        self.assertEqual((self.root / "build/a.o.d").read_text(), "build/a.o: build/mwcc-always\n")


class IncludeLookupTest(unittest.TestCase):
    def test_bom_and_cr_cannot_hide_a_parent_relative_lookup(self):
        for prefix in (b"\xef\xbb\xbf", b"\r"):
            with self.subTest(prefix=prefix):
                body = prefix + b'#include "../outside.h"\r'
                self.assertFalse(cc_cache.mwcc_deps.supported_includes(body))

    def test_multiline_comments_cannot_hide_unsupported_includes(self):
        prefix = b"#/* first\nsecond */include "
        for operand in (b"HEADER", b'"../choice.h"'):
            with self.subTest(operand=operand):
                self.assertFalse(cc_cache.mwcc_deps.supported_includes(prefix + operand + b"\n"))
        self.assertTrue(cc_cache.mwcc_deps.supported_includes(prefix + b'"header.h"\n'))

    def test_dos_control_byte_cannot_hide_a_directive(self):
        body = b'\x1a#include "../outside.h"\n'
        self.assertFalse(cc_cache.mwcc_deps.supported_includes(body))

    def test_wide_source_is_conservative(self):
        body = '#include "../outside.h"\n'
        for encoding in ("utf-16", "utf-32"):
            with self.subTest(encoding=encoding):
                self.assertFalse(cc_cache.mwcc_deps.supported_includes(body.encode(encoding)))


if __name__ == "__main__":
    unittest.main()
