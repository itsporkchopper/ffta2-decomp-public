"""The native linker takes only objects produced by the current prepare run."""
import fcntl
import io
import os
import sys
import tempfile
import types
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest.mock import patch

from tools.native import prepare


class NativeBuildObjectsTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.build = self.root / "build" / "native"
        self.obj = self.build / "obj"
        self.gen = self.build / "gen"
        self.obj.mkdir(parents=True)
        rewritten = self.gen / "rewritten"
        rewritten.mkdir(parents=True)
        self.outputs = [str(rewritten / name) for name in ("first.c", "second.c")]
        self.manifest = self.obj / "objects.txt"
        self.manifest.write_text("build/native/obj/old.o\n")
        (self.obj / "old.o").touch()
        rewrite = types.ModuleType("references.build")
        rewrite.rewrite_all = lambda *args, **kwargs: (self.outputs, 0)
        modules = patch.dict(sys.modules, {"references.build": rewrite})
        modules.start()
        self.addCleanup(modules.stop)
        self.patch(prepare, "ROOT", self.root)
        self.patch(prepare, "OBJ", self.obj)
        self.patch(prepare, "GEN", self.gen)
        self.patch(prepare, "jobs", lambda module: [])
        self.patch(prepare, "program", lambda module: None)
        self.patch(prepare, "stale_repairs", lambda: [])
        import functions
        self.patch(functions, "write_table", lambda *args: (2, 2))
        import hal_functions
        self.patch(hal_functions, "hal_functions", lambda: {})
        self.patch(prepare, "report_symbols", lambda objects: None)
        self.patch(prepare.subprocess, "check_output", lambda *args, **kwargs: b"fixture clang")

    def patch(self, target, attribute, value):
        scope = patch.object(target, attribute, value)
        scope.start()
        self.addCleanup(scope.stop)

    def prepare(self, *args, objects):
        with patch.object(sys, "argv", ["prepare.py", *args]), \
                patch.object(prepare, "compile_objects", return_value=objects), \
                redirect_stdout(io.StringIO()):
            return prepare.main()

    def test_full_build_lists_only_current_objects(self):
        current = [str(self.obj / name) for name in ("first.o", "second.o")]
        self.assertEqual(self.prepare("--objects", objects=current), 0)
        self.assertEqual(self.manifest.read_text().splitlines(), [
            "build/native/obj/first.o", "build/native/obj/second.o",
        ])

    def test_preparation_holds_the_native_build_lock_while_rewriting(self):
        def rewrite(*args, **kwargs):
            fd = os.open(self.build, os.O_RDONLY)
            try:
                with self.assertRaises(BlockingIOError):
                    fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
            finally:
                os.close(fd)
            return self.outputs, 0

        current = [str(self.obj / name) for name in ("first.o", "second.o")]
        with patch.object(sys.modules["references.build"], "rewrite_all", side_effect=rewrite) as mocked:
            self.assertEqual(self.prepare("--objects", objects=current), 0)
        mocked.assert_called_once()

    def test_failed_compile_invalidates_previous_manifest(self):
        current = [str(self.obj / "first.o")]
        self.assertEqual(self.prepare("--objects", objects=current), 1)
        self.assertFalse(self.manifest.exists())

    def test_module_build_cannot_supply_the_link_manifest(self):
        current = [str(self.obj / name) for name in ("first.o", "second.o")]
        self.assertEqual(self.prepare("--module", "main", "--objects", objects=current), 0)
        self.assertFalse(self.manifest.exists())

    def test_failed_check_invalidates_previous_manifest(self):
        current = [str(self.obj / name) for name in ("first.o", "second.o")]
        with patch.object(prepare, "check", return_value=[("first.c", "bad source")]):
            self.assertEqual(self.prepare("--objects", "--check", objects=current), 1)
        self.assertFalse(self.manifest.exists())

    def test_compiler_version_invalidates_unchanged_objects(self):
        source = Path(self.outputs[0])
        source.write_text("int example(void) { return 0; }\n")
        objects = [str(self.obj / "first.o")]
        version = b"synthetic clang 1"

        def compile_fixture(command, **kwargs):
            Path(command[-1]).write_bytes(version)
            return types.SimpleNamespace(returncode=0)

        with patch.object(prepare.subprocess, "check_output", side_effect=lambda *args, **kwargs: version), \
                patch.object(prepare.subprocess, "run", side_effect=compile_fixture) as compile_call, \
                redirect_stdout(io.StringIO()):
            self.assertEqual(prepare.compile_objects([str(source)], 1), objects)
            self.assertEqual(prepare.compile_objects([str(source)], 1), objects)
            self.assertEqual(compile_call.call_count, 1)
            version = b"synthetic clang 2"
            self.assertEqual(prepare.compile_objects([str(source)], 1), objects)
            self.assertEqual(compile_call.call_count, 2)
        self.assertEqual(Path(objects[0]).read_bytes(), version)

    def test_edited_source_with_restored_mtime_rebuilds_its_object(self):
        source = Path(self.outputs[0])
        source.write_bytes(b"old")
        original = source.stat()
        obj = self.obj / "first.o"

        def compile_fixture(command, **kwargs):
            Path(command[-1]).write_bytes(source.read_bytes())
            return types.SimpleNamespace(returncode=0)

        with patch.object(prepare.subprocess, "run", side_effect=compile_fixture), \
                redirect_stdout(io.StringIO()):
            self.assertEqual(prepare.compile_objects([str(source)], 1), [str(obj)])
            source.write_bytes(b"new")
            os.utime(source, ns=(original.st_atime_ns, original.st_mtime_ns))
            self.assertEqual(prepare.compile_objects([str(source)], 1), [str(obj)])
            self.assertEqual(obj.read_bytes(), b"new")

    def test_failed_compile_object_is_never_reused(self):
        source = Path(self.outputs[0])
        source.write_text("int example(void) { return 0; }\n")
        obj = self.obj / "first.o"

        def compile_fixture(command, **kwargs):
            Path(command[-1]).write_bytes(b"incomplete" if failed else b"complete")
            return types.SimpleNamespace(returncode=int(failed), stderr="compiler failed")

        failed = False
        with patch.object(prepare.subprocess, "check_output", return_value=b"synthetic clang"), \
                patch.object(prepare.subprocess, "run", side_effect=compile_fixture) as compile_call, \
                redirect_stdout(io.StringIO()):
            self.assertEqual(prepare.compile_objects([str(source)], 1), [str(obj)])
            source.write_text("int example(void) { return 1; }\n")
            # Force the source past the first object even on a coarse filesystem.
            newer = obj.stat().st_mtime_ns + 1_000_000
            os.utime(source, ns=(newer, newer))
            failed = True
            self.assertEqual(prepare.compile_objects([str(source)], 1), [])
            self.assertEqual(obj.read_bytes(), b"complete")
            self.assertEqual(list(self.obj.glob(".*.tmp")), [])
            failed = False
            self.assertEqual(prepare.compile_objects([str(source)], 1), [str(obj)])
            self.assertEqual(compile_call.call_count, 3)
        self.assertEqual(obj.read_bytes(), b"complete")

    def test_failed_compile_drops_incompatible_compiler_stamp(self):
        stamp = self.obj / ".stamp"
        stamp.write_text("old-flags")
        compile_failure = types.SimpleNamespace(returncode=1, stderr="compiler failed")
        with patch.object(prepare.subprocess, "run", return_value=compile_failure), \
                redirect_stdout(io.StringIO()):
            self.assertEqual(prepare.compile_objects(self.outputs, 1), [])
        self.assertFalse(stamp.exists())

    def test_module_compile_cannot_update_incompatible_compiler_stamp(self):
        stamp = self.obj / ".stamp"
        stamp.write_text("old-flags")
        def compile_fixture(command, **kwargs):
            Path(command[-1]).touch()
            return types.SimpleNamespace(returncode=0)

        with patch.object(sys, "argv", ["prepare.py", "--module", "main", "--objects"]), \
                patch.object(prepare.subprocess, "run", side_effect=compile_fixture), \
                redirect_stdout(io.StringIO()):
            self.assertEqual(prepare.main(), 0)
        self.assertFalse(stamp.exists())


if __name__ == "__main__":
    unittest.main()
