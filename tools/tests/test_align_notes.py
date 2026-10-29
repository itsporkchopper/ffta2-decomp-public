"""align.py's one-line notes for ldm/stm merges and selection idioms."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import align  # noqa: E402


def run(rom, ours):
    seq_r = [(4 * k, t) for k, t in enumerate(rom)]
    seq_o = [(4 * k, t) for k, t in enumerate(ours)]
    return [[("replace", 0, len(rom), 0, len(ours))]], seq_r, seq_o


class NoteTests(unittest.TestCase):
    def test_ldm_merge(self):
        groups, r, o = run(["ldr r0, [r5, #4]", "ldr r2, [r5]"], ["ldm r5, {r0, r1}"])
        self.assertIn("ours merges ldrs into ldm [r5]", align.ldm_note(r, o, groups))
        self.assertEqual(align.ldm_note(r, r, run(["ldr r0, [r5]"], ["ldr r0, [r5]"])[0]), "")

    def test_subs_fold(self):
        groups, r, o = run(["subs r4, r4, #1", "bne X"], ["sub r4, r4, #1", "cmp r4, #0", "bgt X"])
        self.assertIn("the ROM folds the compare into subs", align.idiom_note(r, o, groups))

    def test_byte_constant(self):
        groups, r, o = run(["movne r0, #255"], ["mvnne r0, #0"])
        self.assertIn("255", align.idiom_note(r, o, groups))

    def test_if_conversion_either_way(self):
        groups, r, o = run(["strne r2, [r0]", "strne r2, [r0, #4]", "strhne r1, [r0, #8]"],
                           ["beq X", "str r2, [r0]", "str r2, [r0, #4]", "strh r1, [r0, #8]"])
        self.assertIn("the ROM runs an arm as 3 conditional instruction(s) where ours branches",
                      align.ifconv_note(r, o, groups))
        groups, r, o = run(["bne X", "mov r0, #1"], ["moveq r0, #1"])
        self.assertIn("ours runs an arm as 1 conditional", align.ifconv_note(r, o, groups))
        groups, r, o = run(["cmp r0, #1", "cmpne r0, #2"], ["cmp r0, #2", "cmpne r0, #1"])
        self.assertEqual(align.ifconv_note(r, o, groups), "")      # compare chains are not arms

