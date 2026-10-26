import sys
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import callargs


class BlockTransferTests(unittest.TestCase):
    def test_block_transfer_modes_are_not_conditions(self):
        self.assertEqual(callargs._split_cond("ldmib"), ("ldmib", False))
        self.assertEqual(callargs._split_cond("stmib"), ("stmib", False))
        self.assertEqual(callargs._split_cond("ldmibeq"), ("ldmib", True))
        self.assertEqual(callargs._split_cond("ldmeqib"), ("ldmib", True))
        self.assertEqual(callargs._split_cond("ldmia"), ("ldmia", False))
        self.assertEqual(callargs._split_cond("ldrb"), ("ldrb", False))
        self.assertEqual(callargs._split_cond("ldrbmi"), ("ldrb", True))

    def test_ldmib_defines_its_registers(self):
        asm = {"rng": ["rng:", "ldmib r1, {r0, r3}", "add r0, r0, r3", "bx lr"]}
        syms = {"rng": SimpleNamespace(kind="function")}
        callargs._READS_CACHE.clear()
        with patch.object(callargs, "asm_lines", side_effect=lambda n: asm.get(n)), \
                patch.object(callargs, "load_symbols", return_value=syms):
            self.assertEqual(callargs.callee_reads("rng"), (["r1"], []))
        callargs._READS_CACHE.clear()


class TailArgumentTests(unittest.TestCase):
    def setUp(self):
        callargs._READS_CACHE.clear()
        self.asm = {
            "wrapper": [
                "wrapper:", "ldr ip, .L_target", "add r0, r0, #0x2000",
                "ldr r0, [r0, #0x5a0]", "bx ip",
                ".L_target: .word target",
            ],
            "target": ["target:", "ldr r0, [r0]", "cmp r1, #0", "bx lr"],
        }
        self.symbols = {name: SimpleNamespace(kind="function") for name in self.asm}
        self.patchers = [
            patch.object(callargs, "asm_lines", side_effect=lambda name: self.asm.get(name)),
            patch.object(callargs, "load_symbols", return_value=self.symbols),
        ]
        for patcher in self.patchers:
            patcher.start()
            self.addCleanup(patcher.stop)
        self.addCleanup(callargs._READS_CACHE.clear)

    def test_literal_tail_wrapper_inherits_live_second_argument(self):
        # The ROM's 0205d828 -> 02041624 wrapper leaves r1 untouched.
        self.assertEqual(callargs.callee_reads("wrapper"), (["r0", "r1"], []))

    def test_wrapper_initialized_argument_is_not_an_entry_argument(self):
        self.asm["wrapper"].insert(2, "mov r1, #0")
        self.assertEqual(callargs.callee_reads("wrapper"), (["r0"], []))

    def test_uncertain_jump_targets_do_not_inherit_arguments(self):
        for intervening in [
            ["mov ip, #0"], ["movne ip, #0"], ["bl unknown"],
            ["join:"], ["bne join", "join:"],
            ["ldmia ip!, {r4}"], ["stmia ip!, {r4}"],
            ["ldr r4, [ip], #4"], ["str r4, [ip, #4]!"],
        ]:
            with self.subTest(intervening=intervening):
                callargs._READS_CACHE.clear()
                self.asm["wrapper"] = [
                    "wrapper:", "ldr ip, .L_target", "ldr r0, [r0]",
                    *intervening, "bx ip", ".L_target: .word target",
                ]
                self.assertNotIn("r1", callargs.callee_reads("wrapper")[0])

    def test_return_data_and_unknown_literals_are_not_function_tails(self):
        for branch, literal, kind in [
            ("bx lr", "target", "function"),
            ("bxne ip", "target", "function"),
            ("bx ip", "target", "data"),
            ("bx ip", "missing", "function"),
            ("bx ip", "target + 4", "function"),
        ]:
            with self.subTest(branch=branch, literal=literal, kind=kind):
                callargs._READS_CACHE.clear()
                self.symbols["target"].kind = kind
                self.asm["wrapper"] = [
                    "wrapper:", "ldr ip, .L_target", "ldr r0, [r0]",
                    branch, ".L_target: .word " + literal,
                ]
                self.assertEqual(callargs.callee_reads("wrapper"), (["r0"], []))

    def test_register_range_load_can_clobber_jump_register(self):
        self.asm["wrapper"] = [
            "wrapper:", "ldr r6, .L_target", "ldr r0, [r0]",
            "ldmia r4, {r4-r7}", "bx r6", ".L_target: .word target",
        ]
        self.assertEqual(callargs.callee_reads("wrapper"), (["r0"], []))

    def test_doubleword_load_can_clobber_jump_register_as_second_destination(self):
        for mnemonic in ["ldrd", "ldrdne", "ldrned"]:
            with self.subTest(mnemonic=mnemonic):
                callargs._READS_CACHE.clear()
                self.asm["wrapper"] = [
                    "wrapper:", "ldr r3, .L_target",
                    mnemonic + " r2, r3, [r0]", "bx r3", ".L_target: .word target",
                ]
                self.assertEqual(callargs.callee_reads("wrapper"), (["r0"], []))

    def test_deep_query_does_not_poison_later_root_query(self):
        self.assertEqual(callargs.callee_reads("wrapper", depth=3), (["r0"], []))
        self.assertEqual(callargs.callee_reads("wrapper"), (["r0", "r1"], []))

    def test_nested_tail_cycle_terminates(self):
        self.asm["target"] = [
            "target:", "cmp r1, #0", "ldr ip, .L_again", "bx ip",
            ".L_again: .word wrapper",
        ]
        self.assertEqual(callargs.callee_reads("wrapper"), (["r0", "r1"], []))


class MultiplyArgumentTests(unittest.TestCase):
    def setUp(self):
        callargs._READS_CACHE.clear()
        self.addCleanup(callargs._READS_CACHE.clear)

    def reads(self, *instructions):
        with patch.object(callargs, "asm_lines", return_value=["multiply:", *instructions, "bx lr"]):
            return callargs.callee_reads("multiply")[0]

    def test_mla_destination_is_not_an_incoming_argument(self):
        self.assertEqual(self.reads("mla r3, r0, r1, r2", "cmp r3, #0"),
                         ["r0", "r1", "r2"])

    def test_mla_explicit_addend_is_an_incoming_argument(self):
        self.assertEqual(self.reads("mla r3, r0, r1, r3"), ["r0", "r1", "r3"])

    def test_conditional_mla_preserves_possible_skipped_destination_input(self):
        self.assertEqual(self.reads("mlane r3, r0, r1, r2", "cmp r3, #0"),
                         ["r0", "r1", "r2", "r3"])

    def test_long_accumulate_reads_both_destination_words(self):
        self.assertEqual(self.reads("smlal r0, r1, r2, r3"),
                         ["r0", "r1", "r2", "r3"])


class DirectCallTest(unittest.TestCase):
    def test_blx_to_a_symbol_is_a_direct_call(self):
        self.assertTrue(callargs._direct_call("blx", "blx func_02000c90"))
        self.assertTrue(callargs._direct_call("bl", "bl func_02000c90"))

    def test_blx_to_a_register_is_indirect(self):
        self.assertFalse(callargs._direct_call("blx", "blx r3"))
        self.assertFalse(callargs._direct_call("blx", "blx ip"))


class FlagPathTests(unittest.TestCase):
    def reads(self, body):
        asm = {"f": ["f:", *body]}
        callargs._READS_CACHE.clear()
        with patch.object(callargs, "asm_lines", side_effect=lambda n: asm.get(n)), \
                patch.object(callargs, "load_symbols", return_value={"f": SimpleNamespace(kind="function")}):
            out = callargs.callee_reads("f")[0]
        callargs._READS_CACHE.clear()
        return out

    def test_second_test_of_same_flags_follows_the_consistent_side(self):
        # func_02009650: r3 is loaded under bne and used under a later bne.
        body = ["tst r0, #0x1", "bne .L_a", "b .L_b", ".L_a:", "ldrh r3, [r0]", ".L_b:",
                "bne .L_c", "b .L_d", ".L_c:", "lsr r3, r3, #0x8", ".L_d:", "beq .L_e", "b .L_f",
                ".L_e:", "ldrh r3, [r0, #0x2]", ".L_f:", "orr r0, r0, r3", "bx lr"]
        self.assertEqual(self.reads(body), ["r0"])

    def test_a_new_flag_test_forgets_the_old_outcome(self):
        body = ["tst r0, #0x1", "bne .L_a", "b .L_b", ".L_a:", "ldrh r3, [r0]", ".L_b:",
                "cmp r1, #0x0", "bne .L_c", "bx lr", ".L_c:", "orr r0, r0, r3", "bx lr"]
        self.assertEqual(self.reads(body), ["r0", "r1", "r3"])


class ParamRegsTests(unittest.TestCase):
    def test_double_takes_a_register_pair(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            src = Path(d) / "f.c"
            src.write_text("extern double pw(double, s32);\nextern void g(u8 *, s64 *);\n")
            self.assertEqual(callargs.param_regs(src, "pw", 2), 3)
            self.assertEqual(callargs.param_regs(src, "pw", 1), 2)
            self.assertEqual(callargs.param_regs(src, "g", 2), 2)
            self.assertEqual(callargs.param_regs(src, "missing", 2), 2)


if __name__ == "__main__":
    unittest.main()
