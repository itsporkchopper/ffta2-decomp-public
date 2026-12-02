"""Assembly renames update source text and reject existing source names."""
import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import match  # noqa: E402
import rename  # noqa: E402


class AssemblyRenameTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.config = self.root / "config/usa/arm9"
        (self.config / "overlays").mkdir(parents=True)
        (self.root / "src/main").mkdir(parents=True)
        (self.root / "include").mkdir()
        (self.root / "tools").mkdir()
        self.renames = self.root / "tools/renames.txt"
        self.renames.write_text("")
        (self.config / "symbols.txt").write_text(
            "func_02000010 kind:function addr:0x02000010\n"
            "func_02000020 kind:function addr:0x02000020\n"
            "data_02100000 kind:data addr:0x02100000\n"
        )
        patches = contextlib.ExitStack()
        self.addCleanup(patches.close)
        patches.enter_context(patch.object(rename, "ROOT", self.root))
        patches.enter_context(patch.object(rename, "RENAMES", self.renames))
        patches.enter_context(patch.object(match, "CONFIG", self.config))

    def test_integrate_replays_large_registry_with_exact_words(self):
        script = self.root / "tools/integrate.sh"
        repository_script = Path(__file__).resolve().parent.parent / "integrate.sh"
        script.write_bytes(repository_script.read_bytes())
        # Stop at configure so this test needs no ROM or compiler.
        (self.root / "tools/configure.py").write_text("raise SystemExit(17)\n")
        other_pairs = "".join(f"func_{0x03000000 + i:08x} OS_RegistryEntry{i:05d}\n"
                              for i in range(25000))
        self.renames.write_text("func_02000010 OS_First\nOS_First OS_Final\n" + other_pairs)
        asm = self.root / "src/main/caller space.s"
        asm.write_bytes(b"    bl func_02000010\r\nfunc_02000010_local\r\n")
        header = self.root / "include/shared.h"
        header.write_bytes(b"void func_02000010(void);\n")
        comment = self.root / "src/main/comment.s"
        comment.write_bytes(b"; \xc3\xa9func_02000010\n")
        config = self.config / "symbols.txt"
        for _ in range(2):
            result = subprocess.run(["sh", str(script)], cwd=self.root, capture_output=True)
            self.assertEqual(result.returncode, 17, result.stdout + result.stderr)
            self.assertEqual(asm.read_bytes(), b"    bl OS_Final\r\nfunc_02000010_local\r\n")
            self.assertEqual(comment.read_bytes(), b"; \xc3\xa9OS_Final\n")
            self.assertEqual(header.read_bytes(), b"void OS_Final(void);\n")
            self.assertIn("OS_Final kind:function", config.read_text())

    def test_apply_renames_assembly_files_and_references(self):
        # Removing .s from the rewrite scan must leave this test failing.
        arm = self.root / "src/main/func_02000010.s"
        arm.write_text(
            "    EXPORT func_02000010\nfunc_02000010\n"
            "    IMPORT func_02000020\n    bl func_02000020\n"
            "    IMPORT data_02100000\n    DCD data_02100000\n"
            "func_02000010_local\n"
        )
        thumb = self.root / "src/main/func_02000020.thumb.s"
        thumb.write_text("    EXPORT func_02000020\nfunc_02000020\n    bx lr\n")
        caller = self.root / "src/main/caller.s"
        caller.write_text("    IMPORT func_02000010\n    bl func_02000010\n")
        header = self.root / "include/shared.h"
        header.write_text("void func_02000010(void);\nextern u32 data_02100000;\n")
        delinks = self.config / "delinks.txt"
        delinks.write_text("src/main/func_02000010.s\nsrc/main/func_02000020.thumb.s\n")
        subprocess.run(["git", "init", "-q"], cwd=self.root, check=True)
        subprocess.run(["git", "add", "."], cwd=self.root, check=True)
        pairs = [("func_02000010", "OS_First"), ("func_02000020", "OS_Second"),
                 ("data_02100000", "gAssemblyData")]
        self.assertEqual(rename.validate(pairs), (pairs, []))

        with contextlib.redirect_stdout(io.StringIO()):
            rename.apply(pairs)

        self.assertFalse(arm.exists())
        self.assertFalse(thumb.exists())
        self.assertEqual((arm.parent / "OS_First.s").read_text(),
                         "    EXPORT OS_First\nOS_First\n"
                         "    IMPORT OS_Second\n    bl OS_Second\n"
                         "    IMPORT gAssemblyData\n    DCD gAssemblyData\n"
                         "func_02000010_local\n")
        self.assertEqual((thumb.parent / "OS_Second.thumb.s").read_text(),
                         "    EXPORT OS_Second\nOS_Second\n    bx lr\n")
        self.assertEqual(caller.read_text(), "    IMPORT OS_First\n    bl OS_First\n")
        # Removing include/ from the rewrite scan must leave this failing.
        self.assertEqual(header.read_text(), "void OS_First(void);\nextern u32 gAssemblyData;\n")
        self.assertEqual(delinks.read_text(), "src/main/OS_First.s\nsrc/main/OS_Second.thumb.s\n")
        self.assertEqual(self.renames.read_text(),
                         "func_02000010 OS_First\nfunc_02000020 OS_Second\n"
                         "data_02100000 gAssemblyData\n")

    def test_validate_rejects_names_already_used_in_assembly(self):
        # Omitting .s from the collision scan would accept these local labels.
        for path in ("src/main/local.s", "include/local.s"):
            with self.subTest(path=path):
                source = self.root / path
                source.write_text("AssemblyLocal\n    bx lr\n")
                try:
                    good, bad = rename.validate([("func_02000010", "AssemblyLocal")])
                    self.assertEqual(good, [])
                    self.assertEqual(len(bad), 1)
                    self.assertIn("NEW already occurs", bad[0])
                finally:
                    source.unlink()

    def git_init(self):
        subprocess.run(["git", "init", "-q"], cwd=self.root, check=True)
        subprocess.run(["git", "add", "."], cwd=self.root, check=True)

    def snapshot(self):
        files = {str(p.relative_to(self.root)): p.read_bytes()
                 for p in self.root.rglob("*")
                 if p.is_file() and ".git" not in p.relative_to(self.root).parts}
        index = subprocess.check_output(["git", "ls-files", "--stage"], cwd=self.root)
        return files, index

    def cli(self, command, pairs, *flags):
        # Run the real CLI in a child process, redirecting only its fixture paths.
        code = """import sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
import match, rename
root = Path(sys.argv[2])
rename.ROOT = root
rename.RENAMES = root / 'tools/renames.txt'
match.CONFIG = root / 'config/usa/arm9'
sys.argv = ['rename.py'] + sys.argv[3:]
raise SystemExit(rename.main())
"""
        return subprocess.run(
            [sys.executable, "-B", "-c", code, str(Path(rename.__file__).parent),
             str(self.root), command, str(pairs), *flags],
            cwd=self.root, capture_output=True, text=True)

    def collision_fixture(self):
        src = self.root / "src/main"
        (src / "func_02000010.c").write_text("void func_02000010(void) {}\n")
        (src / "func_02000020.c").write_text("void func_02000020(void) {}\n")
        (src / "func_02000020.s").write_text("func_02000020\n    b func_02000010\n")
        (self.config / "delinks.txt").write_text(
            "src/main/func_02000010.c\nsrc/main/func_02000020.s\n")
        pairs = self.root / "pairs.txt"
        pairs.write_text("func_02000010 OS_UnlockCartridge\n"
                         "func_02000020 OS_UnLockCartridge\n")
        self.git_init()
        return pairs

    def test_cli_rejects_casefold_batch_without_changing_files_or_index(self):
        # Missing portable path validation must fail even on a case-sensitive host.
        pairs = self.collision_fixture()
        before = self.snapshot()
        for command in ("check", "apply"):
            with self.subTest(command=command):
                result = self.cli(command, pairs)
                self.assertEqual(self.snapshot(), before, result.stderr)
                self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
                self.assertIn("BAD", result.stdout)

    def test_direct_apply_preflights_before_any_text_rewrites(self):
        pairs = self.collision_fixture()
        before = self.snapshot()
        caught = None
        try:
            rename.apply(rename.read_pairs(pairs))
        except (ValueError, subprocess.CalledProcessError) as exc:
            caught = exc
        self.assertEqual(self.snapshot(), before)
        self.assertIsInstance(caught, ValueError)

    def test_cli_rejects_occupied_sidecar_destination_before_rewriting(self):
        # Token scans miss sidecars; git mv must not discover this after writes.
        src = self.root / "src/main"
        (src / "func_02000010.c").write_text("void func_02000010(void) {}\n")
        (src / "func_02000010.c.key").write_text("old sidecar\n")
        (src / "OS_First.c.key").write_text("unrelated existing sidecar\n")
        pairs = self.root / "pairs.txt"
        pairs.write_text("func_02000010 OS_First\n")
        self.git_init()
        before = self.snapshot()
        result = self.cli("apply", pairs)
        self.assertEqual(self.snapshot(), before, result.stderr)
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)

    def test_cli_rejects_distinct_owner_object_collision_across_suffixes(self):
        # .c and .s filenames differ, but configure maps both to the same .o.
        src = self.root / "src/main"
        (src / "func_02000010.c").write_text("void func_02000010(void) {}\n")
        (src / "func_02000020.s").write_text("func_02000020\n    bx lr\n")
        pairs = self.root / "pairs.txt"
        pairs.write_text("func_02000010 OS_First\nfunc_02000020 OS_FIRST\n")
        self.git_init()
        before = self.snapshot()
        result = self.cli("apply", pairs)
        self.assertEqual(self.snapshot(), before, result.stderr)
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)

    def test_apply_allows_same_owner_c_draft_and_assembly(self):
        src = self.root / "src/main"
        for suffix in (".c", ".s", ".c.key"):
            (src / ("func_02000010" + suffix)).write_text("func_02000010\n")
        pairs = self.root / "pairs.txt"
        pairs.write_text("func_02000010 OS_First\n")
        self.git_init()
        result = self.cli("apply", pairs)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        for suffix in (".c", ".s", ".c.key"):
            self.assertTrue((src / ("OS_First" + suffix)).is_file())
            self.assertFalse((src / ("func_02000010" + suffix)).exists())
        self.assertEqual(self.renames.read_text(), "func_02000010 OS_First\n")

    def test_case_only_move_of_same_owner_is_allowed(self):
        src = self.root / "src/main"
        (src / "func_02000010.c").write_text("void func_02000010(void) {}\n")
        pairs = self.root / "pairs.txt"
        pairs.write_text("func_02000010 FUNC_02000010\n")
        self.git_init()
        result = self.cli("apply", pairs)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(sorted(p.name for p in src.iterdir()), ["FUNC_02000010.c"])
        self.assertEqual((src / "FUNC_02000010.c").read_text(),
                         "void FUNC_02000010(void) {}\n")

    def test_skip_bad_applies_only_safe_pairs(self):
        src = self.root / "src/main"
        (src / "func_02000010.c").write_text("void func_02000010(void) {}\n")
        (src / "func_02000020.c").write_text("void func_02000020(void) {}\n")
        (src / "func_02000020.c.key").write_text("old sidecar\n")
        (src / "OS_Second.c.key").write_text("existing sidecar\n")
        pairs = self.root / "pairs.txt"
        pairs.write_text("func_02000010 OS_First\nfunc_02000020 OS_Second\n")
        self.git_init()
        result = self.cli("apply", pairs, "--skip-bad")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("BAD", result.stdout)
        self.assertEqual((src / "OS_First.c").read_text(), "void OS_First(void) {}\n")
        self.assertEqual((src / "func_02000020.c").read_text(),
                         "void func_02000020(void) {}\n")
        self.assertEqual((src / "OS_Second.c.key").read_text(), "existing sidecar\n")
        self.assertEqual(self.renames.read_text(), "func_02000010 OS_First\n")


if __name__ == "__main__":
    unittest.main()
