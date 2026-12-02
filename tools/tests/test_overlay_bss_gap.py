"""Preserve the final subword BSS gap without adjusting other inputs."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import lcf_abs


class OverlayTerminalBssGapTests(unittest.TestCase):
    LCF = (
        "SECTIONS {\n    .ov007 : {\n        ALIGNALL(4);\n"
        "        OV007_BSS_START = .;\n"
        "        ClanPubWindow.o(.bss)\n"
        "        _dsd_gap@ov007_0.o(.bss)\n"
        "        MenuWidget_UpdateIndexedTextPanel.o(.bss)\n"
        "        _dsd_gap@ov007_1.o(.bss)\n"
        "        \n        \n        \n"
        "        . = ALIGN(32);\n"
        "        OV007_BSS_END = .;\n"
        "    } > OV007\n}\n"
    )
    DELINKS = (
        "    .bss start:0x02142960 end:0x021429e0 kind:bss align:32\n\n"
        "src/ov007/ClanPubWindow.c:\n    complete\n"
        "    .bss start:0x02142960 end:0x02142964\n\n"
        "src/ov007/MenuWidget_UpdateIndexedTextPanel.c:\n    complete\n"
        "    .bss start:0x02142984 end:0x021429c2\n"
    )

    def test_narrows_only_the_terminal_gap_emitted_by_dsd(self):
        overlays = {"ov007": self.DELINKS}
        result = lcf_abs.add_symbols(self.LCF, [], {}, overlay_delinks=overlays)
        lines = result.splitlines()
        gap = lines.index("        _dsd_gap@ov007_1.o(.bss)")
        marker = lcf_abs.OVERLAY_BSS_GAP_MARKER
        self.assertEqual(lines[gap - 2].strip(), "MenuWidget_UpdateIndexedTextPanel.o(.bss)")
        self.assertEqual(lines[gap - 1].strip(), f"ALIGNALL(2); {marker}")
        self.assertEqual(lines[gap + 1].strip(), f"ALIGNALL(4); {marker}")
        self.assertEqual([line for line in lines if marker not in line], self.LCF.splitlines())
        self.assertEqual(lcf_abs.add_symbols(result, [], {}, overlay_delinks=overlays), result)

    def test_aligned_final_owner_leaves_the_nonterminal_gap_alone(self):
        delinks = self.DELINKS.replace("end:0x02142964\n", "end:0x02142962\n")
        delinks = delinks.replace("end:0x021429c2\n", "end:0x021429c4\n")
        result = lcf_abs.add_symbols(self.LCF, [], {}, overlay_delinks={"ov007": delinks})
        self.assertEqual(result, self.LCF)

    def test_refuses_to_align_a_gap_with_an_unexpected_follower(self):
        unexpected = self.LCF.replace(
            "        _dsd_gap@ov007_1.o(.bss)\n",
            "        _dsd_gap@ov007_1.o(.bss)\n        AnotherOwner.o(.bss)\n",
        )
        with self.assertRaisesRegex(ValueError, "expected a generated final ov007 BSS gap"):
            lcf_abs.add_symbols(unexpected, [], {}, overlay_delinks={"ov007": self.DELINKS})


if __name__ == "__main__":
    unittest.main()
