"""Fail-closed guards for a private p5-based sp6 allocation observer."""
import importlib
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))


def elf_fixture(target="callee", reloc=2, addend=0, code=b"\x1e\xff\x2f\xe1", debug=b"a", data=b"pool"):
    """Small ARM RELA object; relocation points into the function's pool."""
    names = ["", ".text", ".rodata", ".debug_info", ".rela.text", ".symtab", ".strtab", ".shstrtab"]
    shstr = b"\0" + b"".join(n.encode() + b"\0" for n in names[1:])
    strs = b"\0f\0" + target.encode() + b"\0"
    symbols = b"\0" * 16 + struct.pack("<IIIBBH", 1, 0, 0, 0x12, 0, 1)
    symbols += struct.pack("<IIIBBH", 3, 0, 0, 0x10, 0, 0)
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


if __name__ == "__main__":
    unittest.main()
