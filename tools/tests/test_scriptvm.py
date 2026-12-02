import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import scriptvm


def ins(op, length, body=b""):
    b = struct.pack("<bB", op, length) + body
    return b + b"\0" * (length - len(b))


def program(code, funcs=(), nglobals=0, entry=None):
    """A synthetic program: 16-byte header, 8-byte function records, code
    from the next 16-byte boundary."""
    nf = len(funcs)
    cs = (0x10 + 8 * nf + 15) & ~15
    size = cs + len(code)
    head = struct.pack("<HHIII", nf, nglobals, cs, size, cs if entry is None else entry)
    tab = b"".join(struct.pack("<HHHH", fid, (cs + off) >> 4, gt, lt) for fid, off, gt, lt in funcs)
    return head + tab + b"\0" * (cs - 0x10 - 8 * nf) + code


class SweepTests(unittest.TestCase):
    def test_lengths_padding_and_coverage(self):
        code = (ins(29, 4)                                   # enter, padded to 4
                + ins(0, 8, struct.pack("<Hi", 0, 7))         # push_int 7
                + ins(41, 2)                                  # ret_int
                + ins(30, 2)                                  # leave
                + ins(45, 4))                                 # return, padded
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.errors, [])
        self.assertEqual([i.name for i in p.insns], ["enter", "push_int", "ret_int", "leave", "return"])
        self.assertEqual(p.insns[1].args, "7")
        self.assertEqual(p.cover["code"], 2 + 8 + 2 + 2 + 2)
        self.assertEqual(p.cover["insn_padding"], 4)
        self.assertEqual(sum(v for k, v in p.cover.items()), len(p.data))

    def test_switch_length_comes_from_case_count(self):
        # ScriptVm_Run.c: length = (count - 1) * 8 + 12 for opcode 0x22
        body = struct.pack("<h", 2) + struct.pack("<ii", 5, 20) + struct.pack("<ii", 9, 22)
        code = ins(34, 0, body)[:20] + ins(27, 2) + ins(27, 2) + ins(45, 2)
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.errors, [])
        sw = p.insns[0]
        self.assertEqual(sw.length, 20)
        cs = p.code
        self.assertEqual(sw.args, [(5, cs + 20), (9, cs + 22)])
        self.assertEqual(p.check_targets(), [])

    def test_branches_are_relative_to_the_instruction(self):
        code = ins(33, 4, struct.pack("<h", 6)) + ins(27, 2) + ins(45, 2)
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.insns[0].targets, [p.code + 6])
        self.assertEqual(p.check_targets(), [])
        self.assertNotIn(p.code + 4, p.reachable())  # skipped by the jump

    def test_branch_into_an_instruction_is_reported(self):
        code = ins(33, 4, struct.pack("<h", 5)) + ins(0, 8, struct.pack("<Hi", 0, 1)) + ins(45, 2)
        p = scriptvm.Program(program(code)).sweep()
        self.assertTrue(any("not an instruction" in e for e in p.check_targets()))

    def test_unknown_opcode_stops_the_sweep(self):
        p = scriptvm.Program(program(ins(54, 2) + ins(45, 2))).sweep()
        self.assertTrue(any("unknown opcode 54" in e for e in p.errors))

    def test_nonzero_padding_is_an_error(self):
        code = struct.pack("<bBBB", 29, 4, 0, 1) + ins(45, 2)
        p = scriptvm.Program(program(code)).sweep()
        self.assertTrue(any("nonzero padding" in e for e in p.errors))

    def test_length_byte_too_short_for_operands(self):
        code = struct.pack("<bB", 0, 2) + ins(45, 2)
        p = scriptvm.Program(program(code)).sweep()
        self.assertTrue(any("needs 8 bytes" in e for e in p.errors))

    def test_string_operand(self):
        code = ins(53, 10, b"ab.sbn") + ins(45, 2)
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.errors, [])
        self.assertEqual(p.insns[0].text, b"ab.sbn")

    def test_call_and_native_argument_counts(self):
        code = (ins(39, 2) + ins(28, 4, struct.pack("<h", 2))
                + ins(0, 8, struct.pack("<Hi", 0, 1)) + ins(50, 4, struct.pack("<h", -1))
                + ins(0, 8, struct.pack("<Hi", 0, 2)) + ins(50, 4, struct.pack("<h", -2))
                + ins(49, 4, struct.pack("<H", 0x600)) + ins(28, 4, struct.pack("<h", -2))
                + ins(40, 2) + ins(43, 2)
                + ins(48, 8, struct.pack("<Hi", 0, 10)) + ins(40, 2) + ins(45, 2)
                + ins(29, 2) + ins(45, 2))
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.errors, [])
        nat = [i for i in p.insns if i.op == 49][0]
        call = [i for i in p.insns if i.op == 48][0]
        self.assertEqual(p.native_argc()[nat.off], 2)
        self.assertEqual(p.native_argc()[call.off], 0)
        self.assertEqual(call.targets, [call.off + 10])
        self.assertIn(call.off + 10, p.roots())

    def test_variable_operands(self):
        code = (ins(2, 8, struct.pack("<Hhh", 0, -2, 1)) + ins(52, 8, struct.pack("<Hhh", 0, 3, 2))
                + ins(45, 2))
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.insns[0].args, "local[-2]:int")
        self.assertEqual(p.insns[1].args, "&global[3]:float")

    def test_function_tree(self):
        code = ins(29, 2) + ins(45, 14) + ins(29, 2) + ins(45, 14)
        good = program(code, funcs=[(5, 0, 1, 0xFFFF), (9, 16, 0xFFFF, 0xFFFF)], entry=0)
        p = scriptvm.Program(good).sweep()
        self.assertEqual(p.check_tree(), [])
        self.assertEqual(p.check_targets(), [])
        self.assertNotIn(0, p.roots())  # entry 0: entered through the table only
        bad = program(code, funcs=[(5, 0, 0xFFFF, 1), (9, 16, 0xFFFF, 0xFFFF)], entry=0)
        self.assertTrue(scriptvm.Program(bad).sweep().check_tree())

    def test_dead_function_is_labelled(self):
        code = ins(29, 2) + ins(45, 14) + ins(29, 2) + ins(45, 14)
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.dead_functions(), [p.code + 16])


class AssemblyTests(unittest.TestCase):
    def test_round_trip_preserves_operand_bits_and_padding(self):
        code = (ins(1, 8, struct.pack("<HI", 0x1234, 0x7FA01234))
                + ins(53, 10, bytes([34, 59, 92, 255, 0]))
                + ins(34, 0, struct.pack("<hii", 1, -1, 12))
                + ins(45, 6))
        data = program(code)
        self.assertEqual(scriptvm.assemble(scriptvm.listing(scriptvm.Program(data).sweep(), None)), data)

    def test_edit_relocates_switch_branch_and_function_entries(self):
        code = (ins(33, 4, struct.pack("<h", 16))
                + ins(34, 12, struct.pack("<hii", 1, 3, 12))
                + ins(45, 2))
        data = program(code, funcs=[(7, 0, 1, 0xFFFF), (9, 16, 0xFFFF, 0xFFFF)], entry=0)
        text = scriptvm.listing(scriptvm.Program(data).sweep(), None)
        text = text.replace("fn_7:", "fn_7:\n  push_int 42")
        result = scriptvm.Program(scriptvm.assemble(text)).sweep()
        self.assertEqual(result.funcs, [(7, 32, 1, 0xFFFF), (9, 64, 0xFFFF, 0xFFFF)])
        self.assertEqual(result.insns[1].targets, [64])
        self.assertEqual(result.insns[2].targets, [64])
        self.assertEqual(result.check_targets(), [])

    def test_undefined_target_includes_source_line(self):
        with self.assertRaisesRegex(ValueError, r"line 2: .*missing"):
            scriptvm.assemble(".program globals=0 entry=0\njmp missing\n")


class PseudoTests(unittest.TestCase):
    def test_call_pattern_becomes_an_expression(self):
        code = (ins(29, 2) + ins(28, 4, struct.pack("<h", 1))
                + ins(2, 8, struct.pack("<Hhh", 0, 0, 1))             # v0
                + ins(39, 2) + ins(28, 4, struct.pack("<h", 2))
                + ins(2, 8, struct.pack("<Hhh", 0, -2, 1)) + ins(50, 4, struct.pack("<h", -1))
                + ins(0, 8, struct.pack("<Hi", 0, 9)) + ins(50, 4, struct.pack("<h", -2))
                + ins(49, 4, struct.pack("<H", 0x620)) + ins(28, 4, struct.pack("<h", -2))
                + ins(40, 2) + ins(43, 2)
                + ins(0, 8, struct.pack("<Hi", 0, 3)) + ins(8, 2)   # * 3
                + ins(26, 2) + ins(27, 2)
                + ins(2, 8, struct.pack("<Hhh", 0, 0, 1)) + ins(41, 2) + ins(30, 2) + ins(45, 2))
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.errors, [])
        text = scriptvm.pseudo(p, None)
        self.assertIn("v0 = (/*0x620*/native_0x620(arg0, 9) * 3);", text)
        self.assertIn("return v0;", text)


class PseudoJumpTests(unittest.TestCase):
    def test_expression_ended_by_a_jump_is_kept(self):
        # i = i + 1; goto top  (no 'clear': jmp resets the operand stack)
        code = (ins(29, 2) + ins(28, 4, struct.pack("<h", 1))
                + ins(2, 8, struct.pack("<Hhh", 0, 0, 1)) + ins(2, 8, struct.pack("<Hhh", 0, 0, 1))
                + ins(0, 8, struct.pack("<Hi", 0, 1)) + ins(6, 2) + ins(26, 2)
                + ins(33, 4, struct.pack("<h", -28)))
        p = scriptvm.Program(program(code)).sweep()
        self.assertEqual(p.errors, [])
        self.assertIn("v0 = (v0 + 1);", scriptvm.pseudo(p, None))


C_SOURCE = """
#include "script_vm_native.h"
extern s32 Helper(void *);
extern s32 Unit_GetProperty(s32, s32);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gFmtOne[];
const ScriptVmNativeEntry gTestTable[] = {
    { 0x10, NativeA },
    { 0x11, NativeB },
    { 0x12, NativeC },
};
s32 NativeA(void *vm, u32 id) { s32 a; ScriptVm_ReadArguments(vm, gFmtOne, &a); return 2; }
s32 NativeB(void *vm, u32 id) { return Helper(vm); }
s32 NativeC(void *vm, u32 id) { return 2; }
s32 Base(S *self, u32 msg)
{
    s32 x;
    switch (msg - 0x600) {
    case 0:
        ScriptVm_ReadArguments(self, gFmtOne, &x);
        self->scriptResult = Unit_GetProperty(x, 9);
        return 2;
    case 2:
    case 3:
        self->scriptResult = 0;
        return 2;
    default:
        return ScriptVm_DispatchBuiltin(self, msg);
    }
}
s32 Top(void *vm, u32 functionId)
{
    if (ScriptVm_DispatchNativeFunction(vm, functionId, gTestTable, 2) >= 0) return 2;
    switch (functionId) {
    case 0x10: goto L10;
    case 0x700: goto L700;
    }
    goto Ldef;
    L700:;
        Helper(vm);
        goto Ldef;
    L10:;
        return 2;
    Ldef:
    return Base(vm, functionId);
}
"""


class DispatchTests(unittest.TestCase):
    def setUp(self):
        funcs, tables = {}, {}
        scriptvm.index_source(C_SOURCE, str(Path(scriptvm.ROOT) / "src/main/Test.c"), funcs, tables)
        self._saved = scriptvm._CINDEX, scriptvm.read_cstr
        scriptvm.reset_caches()
        scriptvm._CINDEX = (funcs, tables)
        scriptvm.read_cstr = lambda sym: {"gFmtOne": "%d"}.get(sym)

    def tearDown(self):
        scriptvm._CINDEX, scriptvm.read_cstr = self._saved
        scriptvm.reset_caches()

    def test_chain_order_count_offset_and_prehook(self):
        ch = scriptvm.Chain("Top")
        kinds = [(l[0], l[1]) for l in ch.layers]
        self.assertEqual(kinds, [("Top", "table"), ("Top", "switch"), ("Top", "fallback"),
                                 ("Base", "switch"), ("Base", "terminal")])
        # the literal 2 limits the table to its first two entries
        self.assertIn(0x10, ch.natives)
        self.assertIn(0x11, ch.natives)
        self.assertNotIn(0x12, ch.natives)
        self.assertEqual(ch.natives[0x10].name, "NativeA")  # table first, case 0x10 shadowed
        self.assertEqual(ch.natives[0x10].argc, 1)
        self.assertIsNone(ch.natives[0x11].argc)  # hands the VM to Helper
        self.assertEqual(ch.natives[0x600].name, "Unit_GetProperty(a0,9)")
        self.assertEqual(ch.natives[0x600].argc, 1)
        self.assertEqual(ch.natives[0x602].name, "0")
        self.assertEqual(ch.natives[0x603].name, "0")
        # 0x700 runs Helper and then falls into Base, which has no 0x700
        self.assertIn(0x700, ch.prehooks)
        self.assertEqual(ch.natives[0x700].kind, "prehook")


if __name__ == "__main__":
    unittest.main()
