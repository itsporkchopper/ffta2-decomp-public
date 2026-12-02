import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import bss_size
import match
from lcf_abs import LinkerAlias


class BssSizeTests(unittest.TestCase):
    def test_derives_terminal_alias_size_from_native_object(self):
        first = match.Sym("gStatus", "main", 0x3000, 0, "bss", "")
        alias = match.Sym("gRequest", "main", 0x3003, 0, "bss", "")
        successor = match.Sym("gNext", "main", 0x3010, 0, "bss", "")
        config = {s.name: s for s in (first, alias, successor)}
        sections = [dict(name=".bss", flags=2, align=1, size=5, type=8, off=0)]
        exported = [dict(name="gStatus", bind=1, type=1, shndx=0, value=0, size=5)]
        elf = (b"", sections, exported, {})
        aliases = {alias.name: LinkerAlias(first.name, 3, "Status.o", ".bss")}
        with patch.object(match, "module_image", return_value=(0, b"")), \
                patch.object(match, "load_relocs", return_value={}):
            self.assertEqual(bss_size.prove_extent(elf, first, 0x3005, config, aliases), (alias, 2))
            exported[0]["size"] = 4
            with self.assertRaisesRegex(ValueError, "gRequest.*end"):
                bss_size.prove_extent(elf, first, 0x3005, config, aliases)

    def test_derives_only_terminal_size_and_requires_exact_end(self):
        first = match.Sym("gFirst", "main", 0x3000, 0, "bss", "")
        last = match.Sym("gLast", "main", 0x3004, 0, "bss", "")
        successor = match.Sym("gNext", "main", 0x3010, 0, "bss", "")
        config = {s.name: s for s in (first, last, successor)}
        sections = [dict(name=".text", flags=2, align=4, size=4),
                    dict(name=".bss", flags=2, align=4, size=12, type=8, off=0)]
        exported = [dict(name="gFirst", bind=1, type=1, shndx=1, value=0, size=4),
                    dict(name="gLast", bind=1, type=1, shndx=1, value=4, size=8)]
        elf = (bytes(4), sections, exported, {})
        with patch.object(match, "module_image", return_value=(0, b"")), \
                patch.object(match, "load_relocs", return_value={}):
            self.assertEqual(bss_size.prove_extent(elf, first, 0x300c, config, {}), (last, 8))
            exported[1]["size"] = 7
            with self.assertRaisesRegex(ValueError, "gLast.*end"):
                bss_size.prove_extent(elf, first, 0x300c, config, {})

    def test_only_updates_the_proven_record_and_is_idempotent(self):
        terminal = match.Sym("gLast", "main", 0x3004, 0, "bss", "")
        original = "gLast kind:bss addr:0x00003004\ngNext kind:bss addr:0x00003010\n"
        proposed = "gLast kind:bss(size=0x8) addr:0x00003004\ngNext kind:bss addr:0x00003010\n"
        self.assertEqual(bss_size.annotate(original, [(terminal, 8)]), proposed)
        self.assertEqual(bss_size.annotate(proposed, [(terminal, 8)]), proposed)
        with self.assertRaisesRegex(ValueError, "gLast"):
            bss_size.annotate(proposed, [(terminal, 4)])

    def test_shrink_size_requires_the_exact_previous_size(self):
        terminal = match.Sym("gLast", "main", 0x3004, 4, "bss", "")
        old = "gLast kind:bss(size=0x4) addr:0x00003004\n"
        new = "gLast kind:bss(size=0x1) addr:0x00003004\n"
        self.assertEqual(bss_size.annotate(old, [(terminal, 1)], shrink_size_from=4), new)
        self.assertEqual(bss_size.annotate(new, [(terminal, 1)], shrink_size_from=4), new)
        with self.assertRaisesRegex(ValueError, "gLast"):
            bss_size.annotate(old, [(terminal, 1)], shrink_size_from=8)
