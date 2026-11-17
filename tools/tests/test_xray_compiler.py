"""Fail-closed guards for a private p5-based sp6 allocation observer."""
import importlib
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))


def elf_fixture(target="callee", reloc=2, addend=0, code=b"\x1e\xff\x2f\xe1", debug=b"a", data=b"pool", alias=None):
    """Small ARM RELA object; relocation points into the function's pool."""
    names = ["", ".text", ".rodata", ".debug_info", ".rela.text", ".symtab", ".strtab", ".shstrtab"]
    shstr = b"\0" + b"".join(n.encode() + b"\0" for n in names[1:])
    strs = b"\0f\0" + target.encode() + b"\0"
    symbols = b"\0" * 16 + struct.pack("<IIIBBH", 1, 0, 0, 0x12, 0, 1)
    symbols += struct.pack("<IIIBBH", 3, 0, 0, 0x10, 0, 0)
    if alias:
        symbols += struct.pack("<IIIBBH", len(strs), 0, 0, 2, 0, 1)
        strs += alias.encode() + b"\0"
    payloads = [b"", code + b"\0" * 4, data, debug,
                struct.pack("<IIi", 4, (2 << 8) | reloc, addend), symbols, strs, shstr]
    kinds = [0, 1, 1, 1, 4, 2, 3, 3]
    flags = [0, 6, 2, 0, 0, 0, 0, 0]
    result = bytearray(52)
    result[:16] = b"\x7fELF\x01\x01\x01" + b"\0" * 9
    headers = []
    for i, p in enumerate(payloads):
        result.extend(b"\0" * (-len(result) % 4))
        off = len(result)
        result.extend(p)
        headers.append((shstr.index(names[i].encode() + b"\0") if i else 0, kinds[i], flags[i], 0,
                        off, len(p), 5 if i == 4 else 6 if i == 5 else 0,
                        1 if i in (4, 5) else 0, 4 if i in (1, 2, 4, 5) else 1,
                        12 if i == 4 else 16 if i == 5 else 0))
    result.extend(b"\0" * (-len(result) % 4))
    shoff = len(result)
    for h in headers:
        result.extend(struct.pack("<10I", *h))
    struct.pack_into("<HHIIIIIHHHHHH", result, 16, 1, 40, 1, 0, 0, shoff, 0, 52, 0, 0, 40, len(headers), 7)
    return bytes(result)


class CompilerGuardsTest(unittest.TestCase):
    def setUp(self):
        try:
            self.m = importlib.import_module("xray_compiler")
        except ModuleNotFoundError:
            self.fail("guarded diagnostic primitives are not implemented")
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def objects(self, **changed):
        a, b = self.root / "a.o", self.root / "b.o"
        a.write_bytes(elf_fixture())
        b.write_bytes(elf_fixture(**changed))
        return a, b

    def test_profiles_are_explicit(self):
        self.assertTrue(self.m.supported("2.0/sp1p5"))
        self.assertTrue(self.m.supported("2.0/sp1p6"))
        self.assertFalse(self.m.supported("2.0/sp1p2"))

    def test_guard_checks_stock_hash_window_and_hook_overlap(self):
        import xray
        stock = (xray.ORIG_DIR / "mwccarm.exe").read_bytes()
        out = self.m.apply_rw_guard(stock, [])
        at = self.m.GUARD_OFFSET
        self.assertEqual(out[:at], stock[:at])
        self.assertEqual(out[at:at + 11].hex(), "0fb7460224033c02751290")
        self.assertEqual(out[at + 11:], stock[at + 11:])
        with self.assertRaisesRegex(ValueError, "overlap"):
            self.m.apply_rw_guard(stock, [(at + 2, at + 7)])
        changed = bytearray(stock)
        changed[at] ^= 1
        with self.assertRaises(ValueError):
            self.m.apply_rw_guard(bytes(changed), [])
        changed = bytearray(stock)
        changed[100] ^= 1
        with self.assertRaisesRegex(ValueError, "hash"):
            self.m.apply_rw_guard(bytes(changed), [])

    def test_native_gate_ignores_debug_bytes(self):
        a, b = self.objects(debug=b"different debug record")
        self.m.require_native_parity(a, b, "f")

    def test_native_gate_checks_code_data_relocation_target_and_addend(self):
        for changed in (dict(code=b"\x00\x00\xa0\xe1"), dict(data=b"nope"),
                        dict(target="other"), dict(addend=4)):
            with self.subTest(changed=changed):
                a, b = self.objects(**changed)
                with self.assertRaisesRegex(ValueError, "native"):
                    self.m.require_native_parity(a, b, "f")

    def test_native_gate_rejects_unsupported_reloc_missing_function_and_truncation(self):
        a, b = self.objects(reloc=99)
        with self.assertRaisesRegex(ValueError, "relocation"):
            self.m.require_native_parity(a, b, "f")
        a, b = self.objects()
        with self.assertRaisesRegex(ValueError, "function"):
            self.m.require_native_parity(a, b, "absent")
        b.write_bytes(b.read_bytes()[:-2])
        with self.assertRaises(ValueError):
            self.m.require_native_parity(a, b, "f")

    def test_arm_mapping_symbol_is_not_a_function_alias(self):
        a, b = self.objects(alias="$a")
        # Normalize the fixture pair: presence of a mapping symbol is metadata.
        self.m.require_native_parity(a, b, "f")
        b.write_bytes(elf_fixture(alias="real_alias"))
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            self.m.native_signature(b, "f")

    def test_native_gate_rejects_invalid_table_links_and_layouts(self):
        a, b = self.objects()
        original = a.read_bytes()
        shoff = struct.unpack_from("<I", original, 32)[0]
        cases = [(4, 6, 6), (4, 9, 1), (5, 9, 1), (4, 7, 99),
                 (5, 6, 1), (4, 1, 2), (5, 7, 99)]
        for section, field, value in cases:
            with self.subTest(section=section, field=field, value=value):
                malformed = bytearray(original)
                struct.pack_into("<I", malformed, shoff + section * 40 + field * 4, value)
                b.write_bytes(malformed)
                with self.assertRaises(ValueError):
                    self.m.require_native_parity(a, b, "f")

    def test_xpc_relocations_require_all_four_instruction_bytes(self):
        for kind in (15, 16):
            with self.subTest(kind=kind):
                _, b = self.objects(reloc=kind)
                raw = bytearray(b.read_bytes())
                shoff = struct.unpack_from("<I", raw, 32)[0]
                rel_off = struct.unpack_from("<I", raw, shoff + 4 * 40 + 16)[0]
                struct.pack_into("<I", raw, rel_off, 6)
                b.write_bytes(raw)
                with self.assertRaisesRegex(ValueError, "relocation outside"):
                    self.m.native_signature(b, "f")

    def test_identity_binds_nested_headers_flags_environment_and_executable(self):
        src, hdr, nested, exe = [self.root / n for n in ("f.c", "a.h", "b.h", "cc.exe")]
        src.write_text('#include "a.h"\nint f(void) { return N; }\n')
        hdr.write_text('#include "b.h"\n')
        nested.write_text("#define N 1\n")
        exe.write_bytes(b"compiler")
        args = [src, [self.root], ["-O4"], [exe], {"WIBO_X87_PRECISION": "64"}]
        baseline = self.m.input_identity(*args)
        for path in (src, hdr, nested, exe):
            old = path.read_bytes()
            path.write_bytes(old + b" ")
            self.assertNotEqual(self.m.input_identity(*args), baseline)
            path.write_bytes(old)
        self.assertNotEqual(self.m.input_identity(src, [self.root], ["-O3"], [exe], args[4]), baseline)
        self.assertNotEqual(self.m.input_identity(src, [self.root], args[2], [exe], {}), baseline)
        self.assertNotEqual(baseline.get("environment"), args[4])

    def test_identity_rejects_unresolved_and_computed_includes(self):
        src = self.root / "f.c"
        for text in ('#include "missing.h"\n', '#include HEADER\n'):
            src.write_text(text)
            with self.assertRaisesRegex(ValueError, "include"):
                self.m.input_identity(src, [self.root], [], [], {})

    def test_include_scanning_preserves_comment_markers_inside_literals(self):
        src, hdr = self.root / "f.c", self.root / "a.h"
        src.write_text('const char *s="/*";\n#include "a.h"\nconst char *t="*/";\n')
        hdr.write_text("#define N 1\n")
        a = self.m.input_identity(src, [self.root], [], [], {})
        hdr.write_text("#define N 2\n")
        self.assertNotEqual(a, self.m.input_identity(src, [self.root], [], [], {}))

    def test_source_symlink_resolves_headers_from_the_requested_directory(self):
        actual, logical = self.root / "actual", self.root / "logical"
        actual.mkdir()
        logical.mkdir()
        (actual / "f.c").write_text('#include "local.h"\n')
        (logical / "f.c").symlink_to(actual / "f.c")
        (actual / "local.h").write_text("#define N 1\n")
        header = logical / "local.h"
        header.write_text("#define N 2\n")
        identity = self.m.input_identity(logical / "f.c", [], [], [], {})
        header.write_text("#define N 3\n")
        self.assertNotEqual(identity, self.m.input_identity(logical / "f.c", [], [], [], {}))

    def test_import_header_mutation_changes_identity(self):
        src, header = self.root / "f.c", self.root / "local.h"
        src.write_text('#import "local.h"\nextern int g(int); int f(int p) { return g(p)+N; }\n')
        header.write_text("#define N 7\n")
        identity = self.m.input_identity(src, [self.root], [], [], {})
        header.write_text("#define N 8\n")
        self.assertNotEqual(identity, self.m.input_identity(src, [self.root], [], [], {}))

    def test_trigraph_preprocessing_is_explicitly_refused(self):
        src, header = self.root / "f.c", self.root / "local.h"
        src.write_text('#pragma trigraphs on\n??=include "local.h"\nint f(void) { return N; }\n')
        header.write_text("#define N 7\n")
        with self.assertRaisesRegex(ValueError, "trigraph"):
            self.m.input_identity(src, [self.root], [], [], {})


def complete_trace():
    header = bytearray(46)
    struct.pack_into("<H", header, 0x28, 1)
    insn = "I 100 " + header.hex() + "\n"
    return ("F f\nP 0 16 17 14 0x500f 0 0 4:0\nB 0\n" + insn +
            "N 16 0x2 0 0 value:\nH 16 0 0 0\nS 16\nC 16=4/0x2\nR 1\n" +
            "Z f\nB 0\n" + insn + "E f\n")


class GuardedRunTest(unittest.TestCase):
    def setUp(self):
        import xray
        self.xray = xray
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.src = self.root / "f.c"
        self.src.write_text("int f(int value) { return value; }\n")
        self.trace = complete_trace()
        self.stock_changes = {}
        self.change_source = False
        self.no_dump = False
        self.no_obj = False
        self.fail_stock = False
        self.compiles = []
        self.xray.run.obj = b"stale object"
        self.xray.run.proof = {"stale": True}
        self.addCleanup(setattr, self.xray.run, "obj", None)
        self.addCleanup(setattr, self.xray.run, "proof", None)

    def build(self, directory=None, rw_guard=False):
        self.assertTrue(rw_guard)
        path = Path(directory) / "mwccarm.exe"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(b"private observer")
        return path

    def compile(self, argv, **kw):
        import types
        self.compiles.append(argv)
        stock = "sp1p6" in argv[1]
        if stock and self.fail_stock:
            return types.SimpleNamespace(returncode=1, stdout="stock failed", stderr="")
        out = Path(argv[argv.index("-o") + 1])
        if not self.no_obj:
            out.write_bytes(elf_fixture(**self.stock_changes) if stock else elf_fixture())
        if not stock and not self.no_dump:
            Path(kw["env"]["MWCC_XRAY"]).write_text(self.trace)
        if self.change_source:
            self.src.write_text("int f(int value) { return value + 1; }\n")
        return types.SimpleNamespace(returncode=0, stdout="", stderr="")

    def run_guarded(self, **kwargs):
        import match
        with patch.object(match, "compiler_for", return_value="2.0/sp1p6"), \
                patch.object(match, "load_symbols", return_value={}), \
                patch.object(self.xray, "build", side_effect=self.build), \
                patch.object(self.xray.subprocess, "run", side_effect=self.compile):
            return self.xray.run("f", self.src, **kwargs)

    def assert_refused_before_parse(self, reason):
        with patch.object(self.xray, "parse", wraps=self.xray.parse) as parse:
            with self.assertRaisesRegex(SystemExit, reason):
                self.run_guarded()
            self.assertEqual(parse.call_count, 0)
        self.assertIsNone(self.xray.run.obj)
        self.assertIsNone(self.xray.run.proof)

    def test_success_requires_fresh_stock_compile_and_publishes_bounded_proof(self):
        _, _, ps, final, _ = self.run_guarded()
        self.assertEqual(len(self.compiles), 2)
        self.assertEqual(ps[-1].color[16][0], 4)
        self.assertEqual(len(final.pcode), 1)
        self.assertEqual(self.xray.run.obj, elf_fixture())
        self.assertEqual(self.xray.run.proof["profile"], "p5-rwguard-for-sp6")
        self.assertTrue(self.xray.run.proof["native_parity"])

    def test_existing_scheduler_pressure_records_are_accepted(self):
        self.trace = "V 4 14\n" + complete_trace()
        self.run_guarded()

    def test_native_mismatch_never_consumes_trace(self):
        self.stock_changes = dict(target="wrong_callee")
        self.assert_refused_before_parse("native output differs")

    def test_source_change_never_consumes_trace(self):
        self.change_source = True
        self.assert_refused_before_parse("inputs changed")

    def test_missing_dump_and_object_and_stock_failure_clear_stale_state(self):
        for flag in ("no_dump", "no_obj", "fail_stock"):
            with self.subTest(flag=flag):
                setattr(self, flag, True)
                self.assert_refused_before_parse("output|COMPILE ERROR")
                setattr(self, flag, False)

    def test_truncated_unknown_duplicate_or_missing_argument_trace_is_refused(self):
        good = complete_trace()
        cases = [good.rsplit("E f", 1)[0], good[:-1], good + "mystery\n",
                 good.replace("H 16 0 0 0\n", ""), good.replace("N 16", "N 16 0x2 0 0 value:\nN 16"),
                 good.replace("S 16\n", "S\n"), good.replace("R 1\n", ""),
                 good.replace("E f\n", "T dump truncated\nE f\n")]
        # Explicitly alter an actual header: one operand declared, none emitted.
        first_i = next(line for line in good.splitlines() if line.startswith("I "))
        header = bytearray.fromhex(first_i.split()[2])
        struct.pack_into("<h", header, 44, 1)
        cases.append(good.replace(first_i, "I 100 " + header.hex(), 1))
        for trace in cases:
            with self.subTest(trace=trace[-80:]):
                self.trace = trace
                with self.assertRaises(SystemExit):
                    self.run_guarded()
                self.assertIsNone(self.xray.run.obj)
                self.assertIsNone(self.xray.run.proof)

    def test_debug_observation_itself_is_compared_to_matching_flags(self):
        self.run_guarded(debug=True)
        self.assertIn("-g", self.compiles[0])
        self.assertNotIn("-g", self.compiles[1])

    def test_unsupported_compiler_clears_stale_state(self):
        import match
        with patch.object(match, "compiler_for", return_value="2.0/sp1p2"):
            with self.assertRaisesRegex(SystemExit, "unsupported"):
                self.xray.run("f", self.src)
        self.assertIsNone(self.xray.run.obj)
        self.assertIsNone(self.xray.run.proof)

    def test_search_accepts_the_explicit_sp6_profile(self):
        import match
        import search
        import types
        searcher = types.SimpleNamespace(func="f", outdir=self.root, moves=lambda text: [], log=lambda msg: None)
        (self.root / "tmp").mkdir()
        with patch.object(match, "compiler_for", return_value="2.0/sp1p6"), \
                patch.object(search.shutil, "which", return_value="clang"), \
                patch.object(self.xray, "analyse", return_value={"p": None, "moves": []}) as analyse:
            self.assertEqual(search.Search.xray_variants(searcher, self.src.read_text()), [])
            self.assertEqual(analyse.call_count, 1)


if __name__ == "__main__":
    unittest.main()
