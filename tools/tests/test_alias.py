import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import alias

LISTING = """
    arm_func_start f
f: ; 0x02000000
    push {r4, lr}
    ldr r4, .L_pool
    ldr r0, [r4, #0x14]
    cmp r0, #0x1
    addls pc, pc, r0, lsl #0x2
    b .L_end
    b .L_a
    b .L_b
.L_a:
    add r1, r4, #0x30
    str r0, [r1, #0x4]
    b .L_end
.L_b:
    ldr r4, .L_other
    ldr r0, [r4, #0x8]
    mov r0, r4
    bl g
.L_end:
    strh r0, [r4, #0x2]
    pop {r4, pc}
.L_pool: .word data_a
.L_other: .word data_b
    arm_func_end f
""".splitlines()


class ScanTests(unittest.TestCase):
    def test_mnemonics(self):
        self.assertEqual(alias.split_mnemonic("bls"), ("b", True))
        self.assertEqual(alias.split_mnemonic("bleq"), ("bl", True))
        self.assertEqual(alias.split_mnemonic("ble"), ("b", True))
        self.assertEqual(alias.split_mnemonic("bics"), ("bic", False))
        self.assertEqual(alias.split_mnemonic("strhgt"), ("strh", True))
        self.assertEqual(alias.split_mnemonic("addls"), ("add", True))
        self.assertEqual(alias.split_mnemonic("lsrs"), ("lsr", False))

    def test_offsets_follow_copies_and_jump_tables(self):
        uses, other = alias.scan_base(LISTING, lambda label, op: op == "data_a")
        # +0x2 is reached on the paths where r4 still holds data_a; .L_b reloads r4
        self.assertEqual({o: sorted(m) for o, m in uses.items()}, {0x14: ["ldr"], 0x34: ["str"], 0x2: ["strh"]})
        self.assertEqual(other, [])

    def test_other_word_and_call_argument(self):
        uses, _other = alias.scan_base(LISTING, lambda label, op: op == "data_b")
        self.assertEqual(sorted(uses), [0x2, 0x8])
        self.assertEqual(alias.scan_base.calls, ["+0x0 in r0 at the call to g"])

    def test_walked_pointer_is_not_variables(self):
        loop = ["    arm_func_start w", "w:", "    ldr r4, .L_p", ".L_top:", "    ldr r0, [r4, #0x0]",
                "    add r4, r4, #0x4", "    cmp r0, #0x0", "    bne .L_top", "    bx lr", ".L_p: .word data_a",
                "    arm_func_end w"]
        uses, other = alias.scan_base(loop, lambda label, op: True)
        self.assertTrue(alias.scan_base.walked)
        self.assertLessEqual(len(uses), alias.WALK_LIMIT + 1)
        self.assertTrue(any("walked" in o for o in other))
        alias.scan_base(LISTING, lambda label, op: op == "data_a")
        self.assertFalse(alias.scan_base.walked)

    def test_static_run(self):
        addr = {"f1": 0x100, "f2": 0x200, "f3": 0x300}
        owners = {0: {"f1", "f2"}, 4: {"f3"}, 8: {"f1", "f3"}, 0x30: {"f1"}, 0x34: {"f1"}, 0x38: {"f2"}, 0x3c: {"f3"},
                  0x40: {"f2"}}
        self.assertEqual(alias.static_run(owners, addr), [(0x30, "f1"), (0x34, "f1"), (0x38, "f2"), (0x3c, "f3")])
        sig = dict(users=3, run=alias.static_run(owners, addr), twice=[], interior=[], single_owners=3)
        self.assertTrue(alias.looks_like_section_base(sig)[0])
        struct = {0: {"f1", "f2"}, 4: {"f3"}, 8: {"f1", "f3"}, 0xc: {"f2"}}
        sig = dict(users=3, run=alias.static_run(struct, addr), twice=[], interior=[], single_owners=2)
        self.assertFalse(alias.looks_like_section_base(sig)[0])


class RecordTests(unittest.TestCase):
    def test_alias_text(self):
        a = alias.Alias("0x6c447498:0:20:v34:0:4/1")
        self.assertEqual((a.kind, a.name, a.off, a.size, a.member), (0, "v34", 0, 4, 1))
        self.assertEqual(a.full(), "v34 whole (0x4) [member]")
        self.assertEqual(alias.Alias("0x1:1:5:data_x:1750:1/0").full(), "data_x+0x6d6..0x6d7 [not member]")
        self.assertEqual(alias.Alias("WCP/0").full(), "WORST-CASE")

    def test_overlap_reason(self):
        wcp, static = alias.Alias("WCP/0"), alias.Alias("0x1:0:19:v3c:0:4/0")
        self.assertIn("NOT a member", alias.overlap_reason(0, static, wcp))
        self.assertIn("read the raw record", alias.overlap_reason(1, static, wcp))
        a, b = alias.Alias("0x1:1:5:g:0:2/1"), alias.Alias("0x2:1:6:g:2:2/1")
        self.assertIn("disjoint", alias.overlap_reason(0, a, b))
        self.assertIn("different objects", alias.overlap_reason(0, a, alias.Alias("0x3:0:7:h:0:4/1")))

    def test_records_are_per_function(self):
        dump = "\n".join(["jO 0x10 0x20 1 WCP/0 WCP/0", "Z g", "I 0x10 00", "I 0x20 00", "F f",
                          "jO 0x10 0x20 0 WCP/0 null/-1", "jA 0x20 WCP/0", "Z f", "B 0", "I 0x20 00", "A 0",
                          "I 0x10 00"])
        records, final = alias.function_records(dump, "f")
        self.assertEqual(final, [0x20, 0x10])
        self.assertEqual([r[0] for r in records], ["jO", "jA"])
        self.assertEqual(records[0][3], "0")


if __name__ == "__main__":
    unittest.main()
