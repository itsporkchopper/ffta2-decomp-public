"""Assembly integration regressions; no ROM or toolchain needed."""
import contextlib
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import configure
import match
import asmsrc


class RegisteredSourceTests(unittest.TestCase):
    def test_registered_assembly_wins_over_c_draft_with_same_object(self):
        sources = [Path("src/main/cache.c"), Path("src/main/cache.s")]
        self.assertEqual(configure.registered_sources(sources, {"src/main/cache.s"}), [sources[1]])

    def test_missing_registered_assembly_is_not_replaced_by_c_draft(self):
        self.assertEqual(configure.registered_sources([Path("src/main/cache.c")],
                                                     {"src/main/cache.s"}), [])


class SourcePathTests(unittest.TestCase):
    def test_registered_assembly_takes_priority_over_stale_c_draft(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "src/main"
            folder.mkdir(parents=True)
            (folder / "stub.c").write_text("draft")
            (folder / "stub.s").write_text("assembly")
            sym = match.Sym("stub", "main", 0x1000, 4, "function", "arm")
            with patch.object(match, "ROOT", root), patch.object(match, "registered_files", return_value=[
                    ("main", "src/main/stub.s", 0x1000, 0x1004)]):
                self.assertEqual(match.source_path(sym), folder / "stub.s")

    def test_unregistered_assembly_preserves_c_draft_selection(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "src/main"
            folder.mkdir(parents=True)
            (folder / "stub.c").write_text("draft")
            (folder / "stub.s").write_text("assembly")
            sym = match.Sym("stub", "main", 0x1000, 4, "function", "arm")
            with patch.object(match, "ROOT", root), patch.object(match, "registered_files", return_value=[]):
                self.assertEqual(match.source_path(sym), folder / "stub.c")


class EnvelopeTests(unittest.TestCase):
    def setUp(self):
        self.sym = match.Sym("stub", "main", 0x1002, 4, "function", "thumb")
        self.image = bytes.fromhex("b2a103df7047d4c3")
        self.patches = [
            patch.object(match, "load_symbols", return_value={"stub": self.sym}),
            patch.object(match, "module_image", return_value=(0x1000, self.image)),
            patch.object(match, "module_dirs", return_value=[("main", Path("unused"))]),
            patch.object(match, "load_relocs", return_value={}),
            patch.object(match, "registered_files", return_value=[]),
            patch.object(asmsrc, "relocs", return_value={}),
            patch.object(asmsrc, "by_addr", return_value={"main": {0x1002: [self.sym]}}),
        ]
        for patcher in self.patches:
            patcher.start()
            self.addCleanup(patcher.stop)

    def test_thumb_stub_emits_original_prefix_and_suffix_outside_function_size(self):
        text, _ = asmsrc.Func("stub").render()
        self.assertLess(text.index(".short 0xa1b2"), text.index("\nstub:"))
        self.assertLess(text.index(".size stub, .-stub"), text.index(".short 0xc3d4"))
        self.assertIsNone(match.own_object_problem(self.sym, assembly=True))

    def test_prefix_cannot_consume_another_symbol(self):
        other = match.Sym("padding_label", "main", 0x1000, 0, "label", "")
        with patch.object(match, "load_symbols", return_value={"stub": self.sym, other.name: other}):
            self.assertIn("padding_label", match.own_object_problem(self.sym, assembly=True))

    def test_prefix_cannot_consume_a_previous_function_tail(self):
        other = match.Sym("previous", "main", 0x0ffc, 6, "function", "thumb")
        with patch.object(match, "load_symbols", return_value={"stub": self.sym, other.name: other}):
            self.assertIn("previous", match.own_object_problem(self.sym, assembly=True))

    def test_suffix_cannot_consume_relocation(self):
        with patch.object(match, "load_relocs", return_value={0x1006: ("load", 0x2000)}):
            self.assertIn("relocation", match.own_object_problem(self.sym, assembly=True))

    def test_prefix_cannot_consume_registered_range(self):
        with patch.object(match, "registered_files", return_value=[
                ("main", "src/main/previous.c", 0x0ffc, 0x1002)]):
            self.assertIn("previous.c", match.own_object_problem(self.sym, assembly=True))

    def check_envelope(self, ours, offset=2, relocs=()):
        fsym = dict(name="stub", shndx=1, value=offset, size=4, type=2, bind=1)
        mapping = dict(name="$t", shndx=1, value=offset, size=0, type=2, bind=0)
        elf = (ours, [{}, dict(off=0, size=len(ours))], [fsym, mapping], {1: list(relocs)})
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "stub.s"
            src.write_text("fixture")
            with patch.object(match, "read_elf", return_value=elf), contextlib.redirect_stdout(io.StringIO()):
                return match.check("stub", src, match.MWCC_DEFAULT, quiet=True, obj=Path("unused"))

    def test_assembly_check_accepts_original_envelope(self):
        self.assertTrue(self.check_envelope(self.image))

    def test_assembly_check_rejects_changed_prefix_padding(self):
        self.assertFalse(self.check_envelope(bytes.fromhex("000003df7047d4c3")))

    def test_assembly_check_rejects_changed_suffix_padding(self):
        self.assertFalse(self.check_envelope(bytes.fromhex("b2a103df70470000")))

    def test_assembly_check_rejects_wrong_function_offset(self):
        self.assertFalse(self.check_envelope(self.image[2:], offset=0))

    def test_assembly_check_rejects_extra_section_bytes(self):
        self.assertFalse(self.check_envelope(self.image + b"\x00\x00"))

    def test_assembly_check_rejects_relocated_padding(self):
        reloc = (0, 2, dict(name="stub", shndx=1, value=2), 0)
        self.assertFalse(self.check_envelope(self.image, relocs=[reloc]))

    def test_assembly_registration_uses_envelope(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "src/main/stub.s"
            src.parent.mkdir(parents=True)
            src.write_text("fixture")
            (root / "build").mkdir()
            cfg = root / "config"
            cfg.mkdir()
            (cfg / "delinks.txt").write_text("")
            with patch.object(match, "ROOT", root), \
                    patch.object(match, "module_dirs", return_value=[("main", cfg)]), \
                    patch.object(match, "check", return_value=True), contextlib.redirect_stdout(io.StringIO()):
                match.add("stub", src=src)
            self.assertIn(".text       start:0x00001000 end:0x00001008", (cfg / "delinks.txt").read_text())

    def test_unsafe_generation_returns_failure(self):
        f = asmsrc.Func("stub")
        with tempfile.TemporaryDirectory() as tmp:
            with patch.object(asmsrc, "ROOT", Path(tmp)), \
                    patch.object(asmsrc, "generate", return_value=("fixture", f, [])), \
                    patch.object(match, "own_object_problem", return_value="unsafe padding"), \
                    contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(asmsrc.cmd_gen(["stub"]), 1)


class CliTests(unittest.TestCase):
    def test_help_exits_successfully(self):
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(asmsrc.main(["--help"]), 0)


class RelocationTests(unittest.TestCase):
    def check_object(self, original, ours, relocation, target, rom_reloc=None, thumb=False):
        addr = 0x02001000
        sym = match.Sym("entry", "main", addr, len(original), "function", "thumb" if thumb else "arm")
        dst = match.Sym("target", "main", target, 4, "function", "arm")
        fsym = dict(name="entry", shndx=1, value=0, size=len(ours), type=2)
        elf = (ours, [{}, dict(off=0, size=len(ours))], [fsym], {1: [relocation]})
        with patch.object(match, "load_symbols", return_value={"entry": sym, "target": dst}), \
                patch.object(match, "module_image", return_value=(addr, original)), \
                patch.object(match, "load_relocs", return_value=rom_reloc or {}), \
                patch.object(match, "read_elf", return_value=elf), \
                contextlib.redirect_stdout(io.StringIO()):
            return match.check("entry", Path(__file__), match.MWCC_DEFAULT, quiet=True, obj=Path("entry.o"))

    def test_external_tail_branch_uses_rom_instruction_target(self):
        original = struct.pack("<I", 0xEA000002)  # b entry + 0x10
        ours = struct.pack("<I", 0xEAFFFFFE)
        reloc = (0, 1, dict(name="target", shndx=0), -8)
        self.assertTrue(self.check_object(original, ours, reloc, 0x02001010))

    def test_branch_target_addend_is_checked(self):
        original = struct.pack("<I", 0xEB000002)
        ours = struct.pack("<I", 0xEBFFFFFE)
        reloc = (0, 1, dict(name="target", shndx=0), -4)
        self.assertFalse(self.check_object(original, ours, reloc, 0x02001010,
                                          {0x02001000: ("arm_call", 0x02001010)}))

    def test_relocation_cannot_hide_changed_branch_condition(self):
        original = struct.pack("<I", 0x1B000002)  # blne
        ours = struct.pack("<I", 0xEBFFFFFE)  # bl
        reloc = (0, 1, dict(name="target", shndx=0), -8)
        self.assertFalse(self.check_object(original, ours, reloc, 0x02001010,
                                          {0x02001000: ("arm_call", 0x02001010)}))

    def test_local_pool_label_relocation_uses_its_section_offset(self):
        original = struct.pack("<I", 0x02001004)
        ours = struct.pack("<I", 0)
        reloc = (0, 2, dict(name="local_pool", shndx=1, value=4), 0)
        self.assertTrue(self.check_object(original, ours, reloc, 0x02001010,
                                         {0x02001000: ("load", 0x02001004)}))


class AssemblyContractTests(unittest.TestCase):
    def check_fixture(self, original, ours=None, reloc=None, rom_reloc=None, entry=None,
                      mapping="$a", extra_symbols=(), symbols=(), suffix=".s", extra_sections=()):
        addr = 0x02001000
        ours = original if ours is None else ours
        sym = match.Sym("entry", "main", addr, len(original), "function", "arm")
        dst = match.Sym("target", "main", addr + 0x10, 4, "function", "arm")
        fsym = dict(name="entry", shndx=1, value=0, size=len(ours), type=2, bind=1)
        fsym.update(entry or {})
        osyms = [fsym, dict(name=mapping, shndx=1, value=0, size=0, type=2, bind=0), *extra_symbols]
        elf = (ours, [{}, dict(off=0, size=len(ours)), *extra_sections], osyms, {1: [reloc] if reloc else []})
        syms = {s.name: s for s in [sym, dst, *symbols]}
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / ("entry" + suffix)
            src.write_text("fixture")
            with patch.object(match, "load_symbols", return_value=syms), \
                    patch.object(match, "module_image", return_value=(addr, original)), \
                    patch.object(match, "load_relocs", return_value=rom_reloc or {}), \
                    patch.object(match, "read_elf", return_value=elf), \
                    contextlib.redirect_stdout(io.StringIO()):
                return match.check("entry", src, match.MWCC_DEFAULT, quiet=True, obj=Path("unused"))

    def test_required_rom_load_relocation_cannot_be_replaced_with_equal_bytes(self):
        word = struct.pack("<I", 0x02001010)
        self.assertFalse(self.check_fixture(word, rom_reloc={0x02001000: ("load", 0x02001010)}))

    def test_required_rom_call_relocation_cannot_be_replaced_with_equal_bytes(self):
        code = struct.pack("<I", 0xeb000002)
        self.assertFalse(self.check_fixture(code, rom_reloc={0x02001000: ("arm_call", 0x02001010)}))

    def test_unknown_external_is_not_resolved_from_its_address_suffix(self):
        reloc = (0, 2, dict(name="NONEXISTENT_02001010", shndx=0), 0)
        self.assertFalse(self.check_fixture(struct.pack("<I", 0x02001010), bytes(4), reloc,
                                            {0x02001000: ("load", 0x02001010)}))

    def test_exact_absolute_symbol_convention_still_matches_a_bare_constant(self):
        reloc = (0, 2, dict(name="abs_02001010", shndx=0), 0)
        self.assertTrue(self.check_fixture(struct.pack("<I", 0x02001010), bytes(4), reloc))

    def test_absolute_load_relocation_cannot_stand_in_for_call(self):
        reloc = (0, 2, dict(name="target", shndx=0), 0)
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xeb000002), bytes(4), reloc,
                                            {0x02001000: ("arm_call", 0x02001010)}))

    def test_branch_relocation_cannot_stand_in_for_load(self):
        reloc = (0, 1, dict(name="target", shndx=0), -8)
        self.assertFalse(self.check_fixture(struct.pack("<I", 0x02001010),
                                            struct.pack("<I", 0xebfffffe), reloc,
                                            {0x02001000: ("load", 0x02001010)}))

    def test_explicit_blx_to_arm_does_not_match_a_plain_bl(self):
        reloc = (0, 1, dict(name="target", shndx=0), -8)
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xeb000002),
                                            struct.pack("<I", 0xfafffffe), reloc,
                                            {0x02001000: ("arm_call", 0x02001010)}))

    def test_entry_must_be_global(self):
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xe12fff1e), entry={"bind": 0}))

    def test_entry_must_have_function_type(self):
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xe12fff1e), entry={"type": 0}))

    def test_entry_must_have_explicit_correct_size(self):
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xe12fff1e), entry={"size": 0}))

    def test_entry_mode_must_match_rom_mode(self):
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xe12fff1e), mapping="$t"))

    def test_exported_inner_label_must_keep_its_address(self):
        code = struct.pack("<II", 0xe1a00000, 0xe12fff1e)
        label = match.Sym("inside", "main", 0x02001004, 0, "label", "")
        exported = dict(name="inside", shndx=1, value=0, size=0, type=0, bind=1)
        self.assertFalse(self.check_fixture(code, extra_symbols=[exported], symbols=[label]))

    def test_exported_inner_label_must_stay_global(self):
        code = struct.pack("<II", 0xe1a00000, 0xe12fff1e)
        label = match.Sym("inside", "main", 0x02001004, 0, "label", "")
        exported = dict(name="inside", shndx=1, value=4, size=0, type=0, bind=0)
        self.assertFalse(self.check_fixture(code, extra_symbols=[exported], symbols=[label]))

    def test_extra_allocated_section_cannot_escape_comparison(self):
        section = dict(name=".data", flags=3, size=4, off=4)
        self.assertFalse(self.check_fixture(struct.pack("<I", 0xe12fff1e), extra_sections=[section]))

    def test_c_checker_keeps_existing_address_suffix_compatibility(self):
        reloc = (0, 2, dict(name="NONEXISTENT_02001010", shndx=0), 0)
        self.assertTrue(self.check_fixture(struct.pack("<I", 0x02001010), bytes(4), reloc,
                                           {0x02001000: ("load", 0x02001010)}, suffix=".c"))


if __name__ == "__main__":
    unittest.main()
