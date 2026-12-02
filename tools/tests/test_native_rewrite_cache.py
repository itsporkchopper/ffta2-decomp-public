"""Only real source dependencies should govern the native rewrite cache."""
import os
import tempfile
import unittest
import zlib
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from tools.native.references import build, preprocess
from tools.native.references.build import _sources_of, emission_key


class NativeRewriteCacheTest(unittest.TestCase):
    def test_clang_virtual_line_markers_are_not_file_dependencies(self):
        preprocessed = '''# 1 "src/main/input.c"
# 1 "<built-in>" 1
# 1 "<command line>" 1
# 1 "<scratch space>" 1
# 1 "include/shared.h" 1
# 2 "src/main/input.c" 2
'''
        self.assertEqual(_sources_of(preprocessed), ["include/shared.h", "src/main/input.c"])

    def test_header_edit_with_restored_mtime_invalidates_preprocessing(self):
        with tempfile.TemporaryDirectory() as directory, \
                patch.object(build, "_cache", Path(directory)), \
                patch.object(build, "_flags_key", "fixture"), patch.object(build, "_stats", {}):
            source = str(Path(directory) / "fixture.c")
            header = Path(directory) / "header.h"
            header.write_text("#define VALUE 1\n")
            original = header.stat()
            build._save_preprocessed(source, "int native_fixture(void) { return 1; }\n")
            build._save(source, {"flags": "fixture", "files": {str(header): build._stat(str(header))}})
            self.assertIsNotNone(build._meta(source))

            header.write_text("#define VALUE 2\n")
            os.utime(header, ns=(original.st_atime_ns, original.st_mtime_ns))
            build._stats.clear()
            self.assertIsNone(build._meta(source))

    def test_corrupted_preprocessed_cache_is_rebuilt(self):
        with tempfile.TemporaryDirectory() as directory, patch.object(build, "_cache", Path(directory)):
            source = str(Path(directory) / "fixture.c")
            _, compressed = build._entry(source)
            compressed.write_bytes(b"truncated cache bytes")
            raw = "int native_fixture(void) { return 42; }\n"
            with patch.object(preprocess, "preprocess", return_value=raw) as invoke:
                self.assertEqual(build._source_text(source, {}), (raw, raw))
                self.assertEqual(build._source_text(source, {}), (raw, raw))
            invoke.assert_called_once()
            self.assertEqual(zlib.decompress(compressed.read_bytes()).decode("utf-8"), raw)

    def test_function_reference_tracks_changes_in_abi_classification(self):
        index = SimpleNamespace(ds_objects={}, game_objects=set(), functions={}, game_functions=set(),
                                dispatched={}, variadic=set(), hidden={}, tails={}, word_results=set(),
                                repairs={}, statics={}, object_sizes={})
        plain = emission_key(index)
        index.variadic.add("callback")
        self.assertNotEqual(emission_key(index), plain)


if __name__ == "__main__":
    unittest.main()
