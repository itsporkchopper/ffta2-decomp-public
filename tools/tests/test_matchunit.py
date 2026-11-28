"""Grouped registration checks for section order and relocated data."""
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import match
import matchunit
from lcf_abs import LinkerAlias


class PlacementTests(unittest.TestCase):
    def test_each_kind_keeps_its_own_cursor(self):
        sections = [
            dict(name=".text", flags=2, size=8, align=4),
            dict(name=".bss", flags=2, size=4, align=4),
            dict(name=".text", flags=2, size=4, align=4),
            dict(name=".bss", flags=2, size=16, align=4),
        ]
        ranges = {".text": (0x1000, 0x100c), ".bss": (0x3000, 0x3014)}
        self.assertEqual(matchunit.elf_placement(sections, ranges),
                         {0: 0x1000, 1: 0x3000, 2: 0x1008, 3: 0x3004})

    def test_unclaimed_allocated_section_is_rejected(self):
        sections = [dict(name=".data", flags=2, size=4, align=4)]
        with self.assertRaisesRegex(ValueError, "unexpected allocated section"):
            matchunit.elf_placement(sections, {})


class DataTests(unittest.TestCase):
    def verify_table(self, addend):
        module = "main"
        callback = match.Sym("Handler", module, 0x1000, 4, "function", "arm")
        table = match.Sym("gTable", module, 0x2000, 0, "data", "")
        config = {sym.name: sym for sym in (callback, table)}
        section = dict(name=".rodata", type=1, size=8, off=0)
        symbols = [dict(name=table.name, bind=1, shndx=0, value=0)]
        reference = dict(name=callback.name, shndx=0xfff1, value=0)
        elf = (struct.pack("<II", 7, 0), [section], symbols, {0: [(4, 2, reference, addend)]})
        original = struct.pack("<II", 7, callback.addr)
        with patch.object(match, "module_image", return_value=(table.addr, original)), \
                patch.object(match, "load_relocs", return_value={table.addr + 4: ("load", callback.addr)}):
            matchunit.verify_data(elf, {0: table.addr}, {".rodata": (table.addr, table.addr + 8)}, module, config)

    def test_readonly_function_pointer_matches_its_linked_address(self):
        self.verify_table(0)

    def test_wrong_relocated_function_pointer_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "bytes differ"):
            self.verify_table(4)


class AliasTests(unittest.TestCase):
    def test_exported_array_covers_an_alias_at_the_configured_offset(self):
        config = {
            "gTable": match.Sym("gTable", "main", 0x2000, 0, "data", ""),
            "gInterior": match.Sym("gInterior", "main", 0x2004, 0, "data", ""),
        }
        elf = (bytes(8), [dict(name=".rodata", type=1, size=8, off=0)],
               [dict(name="gTable", bind=1, shndx=0, value=0, size=8)], {})
        args = (elf, {0: 0x2000}, {".rodata": (0x2000, 0x2008)}, "main", config)
        with patch.object(match, "module_image", return_value=(0x2000, bytes(8))), \
                patch.object(match, "load_relocs", return_value={}):
            matchunit.verify_data(*args, {"gInterior": LinkerAlias("gTable", 4, "Table.o", ".rodata")})
            with self.assertRaisesRegex(ValueError, "configured interior"):
                matchunit.verify_data(*args, {"gInterior": LinkerAlias("gTable", 2, "Table.o", ".rodata")})


class RegistrationTests(unittest.TestCase):
    def test_grouped_source_cannot_share_an_object_with_registered_assembly(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "build").mkdir()
            src = root / "src/main/Reset.c"
            src.parent.mkdir(parents=True)
            src.touch()
            path = root / "delinks.txt"
            original = (
                "    .text       start:0x00001000 end:0x00002000 kind:code align:4\n"
                "    .rodata     start:0x00002000 end:0x00003000 kind:rodata align:4\n\n"
                "src/main/Reset.s:\n    complete\n    .text       start:0x00001000 end:0x00001004\n"
            )
            path.write_text(original)
            config = {name: match.Sym(name, "main", addr, 0, "data", "")
                      for name, addr in (("gTable", 0x2000), ("gEnd", 0x2004))}
            elf = (bytes(4), [dict(name=".rodata", flags=2, align=4, size=4)], [], {})
            with patch.object(match, "ROOT", root), patch.object(match, "load_symbols", return_value=config), \
                    patch.object(match, "module_dirs", return_value=[("main", root)]), \
                    patch.object(match, "compiler_overrides", return_value={}), \
                    patch.object(match, "compile_src", return_value=(True, "")), \
                    patch.object(match, "read_elf", return_value=elf), patch.object(matchunit, "verify_data"), \
                    patch.object(matchunit, "verify_link_order"):
                with self.assertRaisesRegex(ValueError, "object path.*src/main/Reset.s"):
                    matchunit.register(src, [], [(".rodata", "gTable", "gEnd")])
            self.assertEqual(path.read_text(), original)

    def test_data_only_unit_registers_and_rejects_a_second_range_for_the_same_source(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "build").mkdir()
            src = root / "src/main/Table.c"
            src.parent.mkdir(parents=True)
            src.touch()
            path = root / "delinks.txt"
            path.write_text("    .rodata     start:0x00002000 end:0x00003000 kind:rodata align:4\n")
            config = {name: match.Sym(name, "main", addr, 0, "data", "")
                      for name, addr in (("gTable", 0x2000), ("gNext", 0x2004), ("gEnd", 0x2008))}
            elf = (bytes(4), [dict(name=".rodata", type=1, flags=2, align=4, size=4, off=0)], [], {})
            with patch.object(match, "ROOT", root), patch.object(match, "load_symbols", return_value=config), \
                    patch.object(match, "module_dirs", return_value=[("main", root)]), \
                    patch.object(match, "compiler_overrides", return_value={}), \
                    patch.object(match, "compile_src", return_value=(True, "")), \
                    patch.object(match, "read_elf", return_value=elf), patch.object(matchunit, "verify_data"), \
                    patch.object(matchunit, "verify_link_order"):
                matchunit.register(src, [], [(".rodata", "gTable", "gNext")])
                registered = path.read_text()
                self.assertIn("src/main/Table.c:\n    complete\n    .rodata     start:0x00002000 end:0x00002004", registered)
                with self.assertRaisesRegex(ValueError, "already registered"):
                    matchunit.register(src, [], [(".rodata", "gNext", "gEnd")])
                self.assertEqual(path.read_text(), registered)

    def test_link_order_failure_keeps_the_previous_registration(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "delinks.txt"
            path.write_text("before\n")
            with patch.object(matchunit, "verify_link_order", side_effect=ValueError("cycle")):
                with self.assertRaisesRegex(ValueError, "cycle"):
                    matchunit.write_registration(path, "after\n")
            self.assertEqual(path.read_text(), "before\n")
            self.assertEqual(list(path.parent.iterdir()), [path])


    def test_main_halfword_bss_needs_an_aligned_ownership_span(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            src = root / "src/main/State.c"
            config = {name: match.Sym(name, "main", addr, 0, "bss", "")
                      for name, addr in (("gState", 0x2000), ("gNext", 0x2002))}
            with patch.object(match, "ROOT", root), patch.object(match, "load_symbols", return_value=config):
                with self.assertRaisesRegex(ValueError, "linker word boundary"):
                    matchunit.register(src, [], [(".bss", "gState", "gNext")])

    def test_extend_grouped_unit_with_verified_bss(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "build").mkdir()
            src = root / "src/main/Group.c"
            src.parent.mkdir(parents=True)
            src.touch()
            path = root / "delinks.txt"
            path.write_text(
                "    .text       start:0x00001000 end:0x00002000 kind:code align:4\n"
                "    .bss        start:0x00003000 end:0x00004000 kind:bss align:4\n\n"
                "src/main/Group.c:\n    complete\n    .text       start:0x00001000 end:0x00001008\n"
            )
            funcs = {name: match.Sym(name, "main", addr, 4, "function", "arm")
                     for name, addr in (("First", 0x1000), ("Second", 0x1004))}
            data = {name: match.Sym(name, "main", addr, 0, "bss", "")
                    for name, addr in (("gState", 0x3000), ("gNext", 0x3004))}
            elf = (
                bytes(8),
                [dict(name=".text", flags=2, align=4, size=8), dict(name=".bss", flags=2, align=4, size=4)],
                [dict(name=name, type=2, shndx=0, value=sym.addr - 0x1000) for name, sym in funcs.items()],
                {},
            )
            with patch.object(match, "ROOT", root), patch.object(match, "load_symbols", return_value={**funcs, **data}), \
                    patch.object(match, "module_dirs", return_value=[("main", root)]), \
                    patch.object(match, "compiler_overrides", return_value={}), \
                    patch.object(match, "compile_src", return_value=(True, "")), \
                    patch.object(match, "read_elf", return_value=elf), patch.object(match, "check", return_value=True), \
                    patch.object(matchunit, "verify_data"), patch.object(matchunit, "verify_link_order"):
                matchunit.register(src, ["First", "Second"], [(".bss", "gState", "gNext")])
            result = path.read_text()
            self.assertEqual(result.count("src/main/Group.c:"), 1)
            self.assertIn("    .text       start:0x00001000 end:0x00001008\n"
                          "    .bss        start:0x00003000 end:0x00003004\n", result)
