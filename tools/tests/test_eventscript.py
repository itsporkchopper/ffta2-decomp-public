import struct
import unittest

from tools import eventscript as es

# Synthetic handler C: shapes of the matched handlers, not copies of them.
HANDLERS = r'''
#include "event_script_opcode.h"
extern void Go(u32 a);
extern void Spawn(void *a, u32 b, u32 c);
extern void Consume(u32 p);
extern void TakeSigned(s16 v);
extern void Pass(void);
typedef struct { u8 k0, k1, k2, k3; u16 h4; } Packed;
s32 H_Nop(EventScriptContext *c, u8 *command) { return 0x10; }
s32 H_End(EventScriptContext *c, u8 *command) { return 0x2f; }
s32 H_Byte(EventScriptContext *c, u8 *command) { Go(command[2]); return 0x10; }
s32 H_Jump(EventScriptContext *c, u8 *command)
{
    u32 *v = (u32 *)c;
    s32 x = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24);
    v[4] += (s16)x;
    return 0x10;
}
s32 H_Branch(EventScriptContext *c, u8 *command)
{
    u8 *self = (u8 *)c;
    if (Probe(command[2]) != 0) {
        *(s32 *)(self + 0x10) += (s16)(command[3] | (command[4] << 8));
    }
    return 0x10;
}
s32 H_Fork(EventScriptContext *c, u8 *command)
{
    Spawn(c, (command[3] | (command[4] << 8) | (command[5] << 16) | (command[6] << 24)) + gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength, command[2]);
    return 0x10;
}
s32 H_Data(EventScriptContext *c, u8 *command)
{
    u32 *w = (u32 *)c;
    u32 len = gEventScriptOpcodeTable[command[0] | (command[1] << 8)].byteLength;
    u32 rel = command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24);
    Lists((rel + len) + (w[5] + w[4]));
    return 0x10;
}
s32 H_Signed(EventScriptContext *c, u8 *command) { TakeSigned(command[2] | (command[3] << 8)); return 0x10; }
s32 H_Alias(EventScriptContext *c, u8 *command)
{
    u32 view = (u32)command;
    view = ((u8 *)view)[2];
    Consume(view);
    return 0x10;
}
s32 H_Implicit(EventScriptContext *c, u8 *command) { Callee(); return 0x13; }
s32 Callee(u32 *a, u8 *b) { Go(b[2] | (b[3] << 8)); return 0; }
s32 H_Struct(EventScriptContext *c, u8 *command) { Helper(command); return 0x10; }
s32 Helper(Packed *p) { Go(p->k2); Go(p->h4); return 0; }
void Lists(u8 *d)
{
    s32 i = 0;
    goto cond;
body:
    if (d[0] == 0xff) return;
    if ((d[0] & 0xe0) != 0) {
        d += 2;
    } else {
        d += 3;
    }
    if (d[0] == 0xff) return;
    i++;
cond:
    if (i < 0x22) goto body;
}
s32 Inner(void) { if (Probe(0)) return 0x10; return 0x15; }
s32 H_Ret(EventScriptContext *c, u8 *command) { s32 r; r = Probe(1); if (r == 0) return 0x10; r = Inner(); return r; }
void UpdateTask(void *t)
{
    s32 r;
    r = EventScript_RunUntilYield(t);
    if (r == 0x2d || r == 0x2f) {
        return;
    }
}
'''

TABLE = r'''
#include "event_script_opcode.h"
const EventScriptOpcode gEventScriptOpcodeTable[] = {
    { 2, H_Nop },
    { 2, H_End },
    { 3, H_Byte },
    { 6, H_Jump },
    { 5, H_Branch },
    { 7, H_Fork },
    { 6, H_Data },
};
'''
NOP, END, BYTE, JUMP, BRANCH, FORK, DATA = range(7)


def opset():
    src = es.Source(HANDLERS, "synthetic.c")
    names = list(("H_Nop", "H_End", "H_Byte", "H_Jump", "H_Branch", "H_Fork", "H_Data",
                         "H_Signed", "H_Alias", "H_Implicit", "Callee", "H_Struct", "Helper",
                         "Lists", "Spawn", "Go", "Consume", "Probe", "UpdateTask", "Inner", "H_Ret"))
    sources = es.SourceSet(dict((n, src) for n in names), fallback=False)
    # Undefined externs must not resolve as followable bodies.
    for n in ("Spawn", "Go", "Consume", "Probe"):
        del sources.extra[n]
    ops = es.parse_table(TABLE, "table.c")
    ends, _ = es.end_statuses_from(sources, "UpdateTask")
    return es.OpcodeSet(ops, es.Analyzer(sources), ends)


def h(op, *rest):
    return struct.pack("<H", op) + bytes(rest)


def s32b(v):
    return struct.pack("<i", v)


def event_file(indexed, scripts):
    """Header + indexed section + scripts section, each an offset table of
    its programs followed by them."""
    def section(progs):
        table = b"".join(struct.pack("<I", 4 * len(progs) + sum(len(p) for p in progs[:i]))
                         for i in range(len(progs)))
        return table + b"".join(progs)
    a = section(indexed)
    b = section(scripts)
    hdr = struct.pack("<4I", 0x10, 0x10, 0x10, 0x10 + len(a))
    return hdr + a + b


class TableTests(unittest.TestCase):
    def test_index_is_opcode_and_lines_are_reported(self):
        ops = es.parse_table(TABLE, "table.c")
        self.assertEqual([o.op for o in ops], list(range(7)))
        self.assertEqual(ops[FORK].length, 7)
        self.assertEqual(ops[FORK].handler, "H_Fork")
        self.assertEqual(ops[0].where, "table.c:4")

    def test_short_name(self):
        self.assertEqual(es.short_name("EventScript_OpJumpRelative"), "JumpRelative")
        self.assertEqual(es.short_name("EventScript_StoreMatchingUnitCount"), "StoreMatchingUnitCount")


class AnalyzerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.ops = opset()
        cls.an = cls.ops.analyzer

    def fields(self, name):
        return [(r.off, r.size, r.ctype) for r in self.an.handler(name).fields()]

    def test_terminator_from_update_task_statuses(self):
        self.assertTrue(self.ops.is_terminator(END))
        self.assertFalse(self.ops.is_terminator(NOP))
        self.assertEqual(self.ops.end_statuses, {0x2d, 0x2f})

    def test_jump_reads_four_bytes_uses_s16(self):
        i = self.an.handler("H_Jump")
        self.assertEqual(self.fields("H_Jump"), [(2, 4, "s16")])
        self.assertEqual([k for k, _, _, _ in i.flow], ["jump"])

    def test_conditional_adjust_is_a_branch(self):
        i = self.an.handler("H_Branch")
        self.assertEqual(self.fields("H_Branch"), [(2, 1, "u8"), (3, 2, "s16")])
        kinds = [(k, r.off) for k, r, _, _ in i.flow]
        self.assertEqual(kinds, [("branch", 3)])

    def test_fork_offset_and_thread_field(self):
        i = self.an.handler("H_Fork")
        self.assertEqual(self.fields("H_Fork"), [(2, 1, "u8"), (3, 4, "s32")])
        self.assertEqual([(k, r.off) for k, r, _, _ in i.flow], [("fork", 3)])

    def test_data_pointer_names_its_consumer(self):
        i = self.an.handler("H_Data")
        self.assertEqual([(k, r.off, c) for k, r, _, c in i.flow], [("data", 2, "Lists")])

    def test_signed_callee_parameter(self):
        self.assertEqual(self.fields("H_Signed"), [(2, 2, "s16")])

    def test_reassigned_alias_is_not_followed(self):
        i = self.an.handler("H_Alias")
        self.assertEqual(self.fields("H_Alias"), [(2, 1, "u8")])
        self.assertFalse(any("Consume" in n for n in i.notes))

    def test_implicit_pass_through(self):
        i = self.an.handler("H_Implicit")
        self.assertEqual(self.fields("H_Implicit"), [(2, 2, "u16")])
        self.assertEqual(i.implicit, ["Callee"])

    def test_struct_members(self):
        self.assertEqual(self.fields("H_Struct"), [(2, 1, "u8"), (4, 2, "u16")])

    def test_status_through_last_assigned_call(self):
        i = self.an.handler("H_Ret")
        self.assertEqual(i.returns, {0x10, 0x15})
        self.assertFalse(i.computed_return)

    def test_unproven_bytes(self):
        self.assertEqual(es.operand_text(self.ops.get(BYTE)), "[2]u8")
        self.assertEqual(es.operand_text(_with_len(self.ops, NOP, 4)), "unproven 2,3")

    def test_data_parser_from_c(self):
        p = es.parse_data_consumer(self.an.sources, "Lists")
        self.assertEqual((p.term, p.mask, p.step_set, p.step_clear, p.limit), (0xFF, 0xE0, 2, 3, 0x22))
        d = bytes([0x00, 1, 2, 0xE1, 3, 0xFF, 9])
        self.assertEqual(p.length(d, 0, len(d)), 6)
        self.assertIsNone(p.length(bytes([0x00, 1]), 0, 2))


def _with_len(ops, op, n):
    o = ops.get(op)
    x = es.Opcode(o.op, n, o.handler, o.where)
    x.info = o.info
    return x


class SweepTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.ops = opset()

    def parse(self, data):
        return es.EventFile(data, self.ops, "t").parse()

    def test_full_coverage_with_targets_padding_and_data(self):
        # indexed: one program  BYTE; END; pad
        prog = h(BYTE, 7) + h(END) + b"\xff\xff\xff"
        # script 0: FORK -> T; BRANCH -> L; DATA -> list; END; T: END; L: END
        lst = bytes([0x00, 1, 2, 0xE1, 3, 0xFF])
        fork = h(FORK, 1) + s32b(2 + 5 + 6 + 2)            # past BRANCH, DATA, END
        branch = h(BRANCH, 0) + struct.pack("<h", 6 + 2 + 2)  # past DATA, END, END
        data = h(DATA) + s32b(2 + 2 + 2)                     # past END, END, END
        s0 = fork + branch + data + h(END) + h(END) + h(END) + lst
        s1 = h(JUMP) + s32b(0) + h(END)
        f = self.parse(event_file([prog], [s0, s1]))
        n, bad = f.check_targets()
        self.assertEqual(f.errors, [])
        self.assertEqual(bad, [])
        self.assertEqual(n, 3)
        self.assertEqual(sum(f.cover.values()), len(f.data))
        self.assertEqual(f.cover["unaccounted"], 0)
        self.assertEqual(f.cover["indexed_padding"], 3)
        self.assertEqual(f.cover["scripts_data"], len(lst))
        sc = f.region("scripts")
        self.assertEqual(len(sc.entries), 2)
        kinds = sorted(k for ins in sc.insns for k, _, _ in ins.targets)
        self.assertEqual(kinds, ["branch", "data", "fork", "jump"])

    def test_branch_target_is_relative_to_the_next_command(self):
        s0 = h(BRANCH, 0) + struct.pack("<h", 2) + h(NOP) + h(END)
        f = self.parse(event_file([h(END)], [s0]))
        sc = f.region("scripts")
        b = sc.insns[0]
        self.assertEqual(b.targets[0][1], b.off + 5 + 2)
        self.assertEqual(f.check_targets()[1], [])

    def test_unknown_opcode_is_unaccounted(self):
        s0 = h(BYTE, 1) + h(0x40) + h(END)
        f = self.parse(event_file([h(END)], [s0]))
        self.assertTrue(any("unknown opcode 0x40" in e for e in f.errors))
        self.assertGreater(f.cover["unaccounted"], 0)
        self.assertEqual(sum(f.cover.values()), len(f.data))

    def test_target_off_boundary(self):
        s0 = h(JUMP) + s32b(-3) + h(END)
        f = self.parse(event_file([h(END)], [s0]))
        self.assertEqual(len(f.check_targets()[1]), 1)

    def test_table_count_stops_at_invalid_offset(self):
        lst = bytes([0x00, 1, 2, 0xFF])
        prog = h(DATA) + s32b(-(6 + len(lst))) + h(END)
        sec = struct.pack("<I", 4 + len(lst)) + lst + prog
        idx = struct.pack("<I", 4) + h(END) + b"\xff\xff"
        data = struct.pack("<4I", 0x10, 0x10, 0x10, 0x10 + len(idx)) + idx + sec
        f = self.parse(data)
        self.assertEqual(f.errors, [])
        self.assertEqual(len(f.region("scripts").entries), 1)
        self.assertEqual(f.cover["scripts_data"], len(lst))

    def test_kinds(self):
        self.assertEqual(self.parse(b"").kind, "empty")
        f = self.parse(b"\xff\xff\xff\xff")
        self.assertEqual((f.kind, f.cover["absent_marker"]), ("absent", 4))

    def test_unread_header_copy(self):
        hdr = struct.pack("<4I", 0x20, 0x20, 0x20, 0x28)
        data = hdr + hdr + struct.pack("<I", 4) + h(END) + b"\xff\xff" + struct.pack("<I", 4) + h(END) + b"\xff\xff"
        f = self.parse(data)
        self.assertEqual(f.cover["unread_header_copy"], 16)
        self.assertEqual(f.errors, [])
        self.assertEqual(sum(f.cover.values()), len(data))


class ValueTests(unittest.TestCase):
    def test_sval(self):
        self.assertEqual(es.sval(0xFFFE, "s16"), -2)
        self.assertEqual(es.sval(0x1FFFE, "s16"), -2)
        self.assertEqual(es.sval(0xFF, "u8"), 255)
        self.assertEqual(es.sval(0xFFFFFFFF, "s32"), -1)


if __name__ == "__main__":
    unittest.main()
