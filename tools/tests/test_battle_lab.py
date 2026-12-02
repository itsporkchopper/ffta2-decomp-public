"""Battle Lab report tests."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import battle_lab  # noqa: E402


class BranchTrace(unittest.TestCase):
    def test_conditional_branch_records_observed_destination(self):
        trace = [(0x10, 31, 8), (0x30, 32, 8), (0x38, 0, 8)]
        self.assertEqual(
            battle_lab.branch_trace(trace),
            [
                {"offset": 0x10, "opcode": 31, "next": 0x30, "jumped": True},
                {"offset": 0x30, "opcode": 32, "next": 0x38, "jumped": False},
            ],
        )


class CandidateList(unittest.TestCase):
    def test_follows_ranked_links_in_second_bank(self):
        runtime = 0x02200000
        size = battle_lab.AI_LIST_SIZE
        stride = battle_lab.AI_CANDIDATE_SIZE
        base = runtime + battle_lab.AI_LIST_OFFSET + size
        data = bytearray(2 * size)
        first, second = 8, 8 + stride
        struct.pack_into("<Ihh", data, size, base + second, 2, 2)
        struct.pack_into("<I", data, size + second, base + first)
        struct.pack_into("<Ii", data, size + second + 0x10, 0x02190000, 100)
        struct.pack_into("<Hhh", data, size + second + 0x24, 807, 99, 46)
        struct.pack_into("<Ii", data, size + first + 0x10, 0x0219011C, -2)
        struct.pack_into("<Hhh", data, size + first + 0x24, 805, 95, -10)
        actual = battle_lab.candidates(runtime, 1, data)
        self.assertEqual([row["ability"] for row in actual], [807, 805])
        self.assertEqual([row["score"] for row in actual], [100, -2])
        self.assertEqual([row["primary_estimate"] for row in actual], [46, -10])

        struct.pack_into("<I", data, size + second, base + second)
        with self.assertRaisesRegex(ValueError, "invalid AI candidate link"):
            battle_lab.candidates(runtime, 1, data)


class DamageRecord(unittest.TestCase):
    def test_decodes_signed_effect_value_and_effect_index_bits(self):
        record = bytearray(0x2C)
        struct.pack_into("<IIiI", record, 0, 5, 99, -19, 1)
        struct.pack_into("<I", record, 0x28, 0x403)
        self.assertEqual(battle_lab.effect_records(1, record), [
            {"effect": 3, "flags": 5, "chance": 99, "value": -19, "operation": 1},
        ])


class TurnReport(unittest.TestCase):
    def test_self_effect_does_not_assign_the_attack_tile_to_the_acting_unit(self):
        unit = {"side": "guest", "slot": 4}
        turn = {
            "actor": 1, "tile": [7, 5], "frame": 22750, "program": 38,
            "control_flags": 7, "rng_state": "0" * 16, "branches": [],
            "native_calls": [], "selections": [], "moves": [],
            "actions": [{"ability": 150, "tile": [8, 5], "frame": 22771,
                         "resolved_frame": 23174, "effects": [{
                             "ability": 150, "target": 1, "target_tile": [9, 4],
                             "self_effect": True,
                             "calculations": [], "rolls": [], "hit_gates": [],
                             "results": [{"effect": 0, "operation": 1, "value": 7, "flags": 5}],
                             "hp_writes": [{"target": 1, "before": 113, "after": 106}],
                             "law": [],
                         }]}],
        }
        report = battle_lab.text_report([turn], {1: unit})
        self.assertIn("Ability 150 self-effect on guest slot 4", report)
        self.assertNotIn("guest slot 4 at (9, 4)", report)


class CommandAttribution(unittest.TestCase):
    def test_resolve_picks_the_most_recent_matching_request_once(self):
        trace = battle_lab.Trace({})
        original = {"actor": 10, "ability": 807, "tile": [5, 4]}
        recent = dict(original)
        trace.turns = [{"actions": [original]}, {"actions": [recent]}]
        regs = [0, 0, 0x02200000, 1]
        stack = struct.pack("<IIII", 10, 9, 4, 0)
        descriptor = bytearray(battle_lab.COMMAND_SIZE)
        descriptor[:2] = bytes((5, 4))
        struct.pack_into("<I", descriptor, 0xC, 807)

        trace.resolve(26853, regs, [stack, descriptor])

        self.assertEqual(trace.sequence, {regs[2]: recent})
        self.assertEqual(recent["resolved_frame"], 26853)
        self.assertNotIn("resolved_frame", original)
