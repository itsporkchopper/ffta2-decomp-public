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


class TypedDataTests(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name).resolve()
        self.config = self.root / "config"
        self.config.mkdir()
        self.symbols = self.config / "symbols.txt"
        self.symbols.write_text(
            "gTable kind:data(any) addr:0x00002000 // preserve comment\n"
            "gNext kind:data(any) addr:0x00002004\n"
        )
        (self.config / "delinks.txt").write_text(
            "    .rodata start:0x00001ff0 end:0x00002100 kind:rodata align:4\n"
        )
        (self.root / "build").mkdir()
        self.source = self.root / "src/main/Table.c"
        self.source.parent.mkdir(parents=True)
        self.source.touch()
        self.start_patch(match, "ROOT", self.root)
        self.start_patch(match, "_SYMS", None)
        self.start_patch(match, "module_dirs", return_value=[("main", self.config)])
        self.start_patch(match, "compiler_overrides", return_value={})
        self.start_patch(match, "compile_src", return_value=(True, ""))
        self.start_patch(match, "read_elf", return_value=(
            b"\x01\x02\x03",
            [dict(name="", type=0), dict(name=".rodata", type=1, flags=2, align=4, size=3, off=0)],
            [dict(name="gTable", bind=1, type=1, shndx=1, value=0, size=3)],
            {},
        ))
        self.start_patch(match, "module_image", return_value=(0x2000, b"\x01\x02\x03\x00"))
        self.start_patch(match, "load_relocs", return_value={})

    def start_patch(self, obj, key, *args, **kwargs):
        patcher = patch.object(obj, key, *args, **kwargs)
        self.addCleanup(patcher.stop)
        return patcher.start()

    def test_symbols_load_dsd_data_widths_and_counts(self):
        self.symbols.write_text(
            "Bytes kind:data(byte[57]) addr:0x00002000\n"
            "Halfwords kind:data(short[0x81]) addr:0x00002100\n"
            "Word kind:data(word) addr:0x00002210\n"
            "Unknown kind:data(short[]) addr:0x00002214\n"
            "Any kind:data(any) addr:0x00002218\n"
            "Bss kind:bss(size=0x12) addr:0x00002300\n"
            "Code kind:function(arm,size=0x1c) addr:0x00002400\n"
        )
        self.assertEqual({name: sym.size for name, sym in match.load_symbols().items()},
                         {"Bytes": 57, "Halfwords": 258, "Word": 4, "Unknown": 0,
                          "Any": 0, "Bss": 18, "Code": 28})

    def test_type_data_proves_and_records_exact_extent(self):
        matchunit.type_data(self.source, "gTable", "byte[3]")
        self.assertEqual(match.load_symbols()["gTable"].size, 3)
        self.assertEqual(
            self.symbols.read_text(),
            "gTable kind:data(byte[3]) addr:0x00002000 // preserve comment\n"
            "gNext kind:data(any) addr:0x00002004\n",
        )

    def declare_table_tail(self):
        original = self.symbols.read_text()
        self.symbols.write_text(original.replace(
            "gNext", "gLastView kind:data(any) addr:0x00002001\ngNext", 1,
        ))
        self.source.write_text("// linker-alias: gLastView gTable 1 .rodata\n")

    def test_type_data_sizes_an_explicit_terminal_alias(self):
        self.declare_table_tail()
        matchunit.type_data(self.source, "gLastView", "byte[2]")
        symbols = match.load_symbols()
        self.assertEqual(symbols["gLastView"].size, 2)
        self.assertEqual(symbols["gTable"].size, 0)
        self.assertEqual(symbols["gNext"].size, 0)

    def test_type_data_rejects_an_alias_that_does_not_cover_the_suffix(self):
        self.declare_table_tail()
        original = self.symbols.read_text()
        with self.assertRaisesRegex(ValueError, "compiled size"):
            matchunit.type_data(self.source, "gLastView", "byte")
        self.assertEqual(self.symbols.read_text(), original)

    def test_type_data_requires_the_alias_to_reach_its_configured_base(self):
        self.declare_table_tail()
        original = self.symbols.read_text().replace("0x00002001", "0x00002021")
        self.symbols.write_text(original)
        with patch.object(match, "module_image", return_value=(0x2020, b"\x01\x02\x03")):
            with self.assertRaisesRegex(ValueError, "configured data symbol"):
                matchunit.type_data(self.source, "gLastView", "byte[2]")
        self.assertEqual(self.symbols.read_text(), original)

    def test_type_data_refuses_wrong_extent(self):
        original = self.symbols.read_text()
        with self.assertRaisesRegex(ValueError, "compiled size"):
            matchunit.type_data(self.source, "gTable", "byte[2]")
        self.assertEqual(self.symbols.read_text(), original)

    def test_type_data_refuses_unsupported_kind(self):
        original = self.symbols.read_text()
        with self.assertRaisesRegex(ValueError, "sized DSD data kind"):
            matchunit.type_data(self.source, "gTable", "any,size=0x3")
        self.assertEqual(self.symbols.read_text(), original)

    def test_type_data_refuses_an_overlapping_named_symbol(self):
        original = self.symbols.read_text().replace("00002004", "00002002")
        self.symbols.write_text(original)
        with self.assertRaisesRegex(ValueError, "overlaps gNext"):
            matchunit.type_data(self.source, "gTable", "byte[3]")
        self.assertEqual(self.symbols.read_text(), original)

    def test_type_data_refuses_an_overlapping_sized_predecessor(self):
        original = "gEarlier kind:data(word[2]) addr:0x00001ffc\n" + self.symbols.read_text()
        self.symbols.write_text(original)
        with self.assertRaisesRegex(ValueError, "overlaps gEarlier"):
            matchunit.type_data(self.source, "gTable", "byte[3]")
        self.assertEqual(self.symbols.read_text(), original)

    def test_type_data_refuses_mismatched_rom_bytes(self):
        original = self.symbols.read_text()
        with patch.object(match, "module_image", return_value=(0x2000, bytes(4))):
            with self.assertRaisesRegex(ValueError, "bytes differ"):
                matchunit.type_data(self.source, "gTable", "byte[3]")
        self.assertEqual(self.symbols.read_text(), original)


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
            with self.assertRaisesRegex(ValueError, "configured data symbol"):
                matchunit.verify_data(*args, {"gInterior": LinkerAlias("gTable", 2, "Table.o", ".rodata")})

    def test_configured_alias_can_label_the_start_of_storage(self):
        config = {"gState": match.Sym("gState", "main", 0x2000, 12, "bss", "")}
        elf = (b"", [dict(name=".bss", type=8, size=12, off=0)],
               [dict(name="gStateStorage", bind=1, shndx=0, value=0, size=12)], {})
        aliases = matchunit.source_aliases(
            Path("State.c"), "// linker-alias: gState gStateStorage 0 .bss\n")
        with patch.object(match, "module_image", return_value=(0x2000, b"")), \
                patch.object(match, "load_relocs", return_value={}):
            matchunit.verify_data(elf, {0: 0x2000}, {".bss": (0x2000, 0x200c)}, "main", config, aliases)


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

    def test_data_only_unit_accepts_an_unsymbolized_end_and_preserves_its_range(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "build").mkdir()
            src = root / "src/main/Table.c"
            src.parent.mkdir(parents=True)
            src.touch()
            path = root / "delinks.txt"
            path.write_text("    .rodata     start:0x00002000 end:0x00003000 kind:rodata align:4\n")
            config = {name: match.Sym(name, "main", addr, 0, "data", "")
                      for name, addr in (("gTable", 0x2000), ("gNext", 0x2008), ("gEnd", 0x200c))}
            elf = (bytes(4), [dict(name=".rodata", type=1, flags=2, align=4, size=4, off=0)], [], {})
            with patch.object(match, "ROOT", root), patch.object(match, "load_symbols", return_value=config), \
                    patch.object(match, "module_dirs", return_value=[("main", root)]), \
                    patch.object(match, "compiler_overrides", return_value={}), \
                    patch.object(match, "compile_src", return_value=(True, "")), \
                    patch.object(match, "read_elf", return_value=elf), patch.object(matchunit, "verify_data"), \
                    patch.object(matchunit, "verify_link_order"):
                with self.assertRaisesRegex(ValueError, "needs a sized terminal symbol"):
                    matchunit.register(src, [], [(".rodata", "gTable", "0x2004")])
                self.assertNotIn("Table.c", path.read_text())
                config["gTable"].size = 4
                matchunit.register(src, [], [(".rodata", "gTable", "0x2004")])
                registered = path.read_text()
                self.assertIn("src/main/Table.c:\n    complete\n    .rodata     start:0x00002000 end:0x00002004", registered)
                with self.assertRaisesRegex(ValueError, "already registered"):
                    matchunit.register(src, [], [(".rodata", "gNext", "gEnd")])
                self.assertEqual(path.read_text(), registered)
                unnamed = src.with_name("UnnamedTable.c")
                unnamed.touch()
                matchunit.register(unnamed, [], [(".rodata", "0x2004", "gNext")])
                self.assertIn("src/main/UnnamedTable.c:\n    complete\n"
                              "    .rodata     start:0x00002004 end:0x00002008", path.read_text())

    def test_link_order_failure_keeps_the_previous_registration(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "delinks.txt"
            path.write_text("before\n")
            with patch.object(matchunit, "verify_link_order", side_effect=ValueError("cycle")):
                with self.assertRaisesRegex(ValueError, "cycle"):
                    matchunit.write_registration(path, "after\n")
            self.assertEqual(path.read_text(), "before\n")
            self.assertEqual(list(path.parent.iterdir()), [path])


    def test_main_bss_rejects_a_non_word_start(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            src = root / "src/main/State.c"
            config = {name: match.Sym(name, "main", addr, 0, "bss", "")
                      for name, addr in (("gState", 0x2001), ("gNext", 0x2004))}
            with patch.object(match, "ROOT", root), patch.object(match, "load_symbols", return_value=config):
                with self.assertRaisesRegex(ValueError, "linker word boundary"):
                    matchunit.register(src, [], [(".bss", "gState", "gNext")])

    def test_extend_a_unit_while_preserving_its_registered_ranges(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "build").mkdir()
            src = root / "src/main/Group.c"
            src.parent.mkdir(parents=True)
            src.touch()
            path = root / "delinks.txt"
            module_ranges = (
                "    .text       start:0x00001000 end:0x00002000 kind:code align:4\n"
                "    .bss        start:0x00003000 end:0x00004000 kind:bss align:4\n\n"
            )
            grouped_code = "src/main/Group.c:\n    complete\n    .text       start:0x00001000 end:0x00001008\n"
            grouped_data = "src/main/Group.c:\n    complete\n    .bss        start:0x00003000 end:0x00003004\n"
            first = "\nsrc/main/First.c:\n    complete\n    .text       start:0x00001000 end:0x00001004\n"
            second = "\nsrc/main/Second.c:\n    complete\n    .text       start:0x00001004 end:0x00001008\n"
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
                for starting_layout in (grouped_code, grouped_data + first + second):
                    with self.subTest(starting_layout=starting_layout):
                        path.write_text(module_ranges + starting_layout)
                        matchunit.register(src, ["First", "Second"], [(".bss", "gState", "gNext")])
                        self.assertEqual(path.read_text(), module_ranges + grouped_code
                                         + "    .bss        start:0x00003000 end:0x00003004\n")
                incomplete_layout = module_ranges + grouped_data + first
                path.write_text(incomplete_layout)
                with self.assertRaisesRegex(ValueError, "each old function must have its own registered C source"):
                    matchunit.register(src, ["First", "Second"], [(".bss", "gState", "gNext")])
                self.assertEqual(path.read_text(), incomplete_layout)

                owner = src.with_name("OldOwner.c")
                owned_code = "    .text       start:0x00001000 end:0x00001004\n"
                owned_layout = module_ranges + grouped_data.replace("Group.c", owner.name) + owned_code + second
                path.write_text(owned_layout)
                matchunit.register(src, ["First", "Second"], [(".bss", "gState", "gNext")], [owner])
                self.assertEqual(path.read_text(), module_ranges + grouped_code
                                 + "    .bss        start:0x00003000 end:0x00003004\n")

                wider_layout = owned_layout.replace("end:0x00003004", "end:0x00003008")
                path.write_text(wider_layout)
                with self.assertRaisesRegex(ValueError, "must retain.*OldOwner.c"):
                    matchunit.register(src, ["First", "Second"], [(".bss", "gState", "gNext")], [owner])
                self.assertEqual(path.read_text(), wider_layout)

                elf[1][1]["size"] = 1
                data["gState"].size = 1
                follower = "\nsrc/main/Follower.c:\n    complete\n    .bss        start:0x00003010 end:0x00003014\n"
                original_group = module_ranges + grouped_code + "    .bss        start:0x00003000 end:0x00003004\n" + follower
                path.write_text(original_group)
                byte_range = [(".bss", "gState", "0x3001")]
                matchunit.register(src, ["First", "Second"], byte_range, shrink_bss_from=0x3004)
                self.assertEqual(path.read_text(), original_group.replace("end:0x00003004", "end:0x00003001"))
                path.write_text(original_group)
                with self.assertRaisesRegex(ValueError, "previous BSS end"):
                    matchunit.register(src, ["First", "Second"], byte_range, shrink_bss_from=0x3008)
                self.assertEqual(path.read_text(), original_group)
