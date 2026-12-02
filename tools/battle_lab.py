#!/usr/bin/env python3
"""Explain observed FFTA2 AI turns from a deterministic headless replay."""
from __future__ import annotations

import argparse
import json
import re
import sys
import tempfile
from pathlib import Path

import ram_map
import smoke

USA_SHA1 = "7ec7646c527be6af87e3c7ab0ed454f952842001"
SCENARIOS = {"smoke": ("battle_start", "battle_won"),
             "quest": ("battle_begun", "privilege_lost")}
BRANCHES = {31: "jz", 32: "jnz", 33: "jump", 34: "switch", 36: "loop"}
AI_NATIVES = {
    0x500: "request move or turn", 0x501: "queue facing", 0x502: "queue ability",
    0x503: "reset commands", 0x560: "build candidates", 0x561: "score candidates",
    0x570: "select ability and position", 0x574: "select paired abilities",
    0x577: "select ability at position", 0x57B: "select against target unit",
}
UNIT_FLAGS = {"enemy": 1, "guest": 4}
AI_LIST_OFFSET, AI_LIST_SIZE, AI_CANDIDATE_SIZE = 0x20E8, 0x6C08, 0x48
COMMAND_SIZE, COMMAND_CAPACITY = 0x1C, 6


def symbols() -> dict[str, int]:
    path = smoke.ROOT / "config" / "usa" / "arm9" / "symbols.txt"
    return {name: int(address, 16) for name, address in re.findall(
        r"^(\w+) kind:\S+ addr:0x([0-9a-fA-F]+)\b", path.read_text(), re.M)}


def memory(reg=None, offset=0, length=4, *, base=0, deref=False, pointer_offset=0, index=None):
    spec = {"offset": f"{offset:x}", "len": length}
    spec.update({"reg": reg} if reg is not None else {"base": f"{base:x}"})
    if deref:
        spec.update(deref=True, pointer_offset=f"{pointer_offset:x}")
    if index is not None:
        spec["index"] = index
    return spec


def install_probes(player, sym: dict[str, int]) -> dict[int, str]:
    labels = {}

    def add(label, symbol, delta=0, reads=(), filters=()):
        pc = sym[symbol] + delta
        if pc in labels:
            raise ValueError(f"duplicate Battle Lab PC 0x{pc:08x}")
        labels[pc] = label
        address = {"pc": f"{pc:08x}"}
        player.send(dict(address, cmd="probe"))
        for read in reads:
            player.send(dict(address, cmd="probe_read", **read))
        for spec, mask, expected in filters:
            player.send(dict(address, cmd="probe_filter", **spec, mask=f"{mask:x}",
                             expected=f"{expected:x}"))

    # These instruction offsets are for the verified USA ROM. The build map
    # supplies the containing symbols, and the snapshots follow the battle
    # action, Unit and ScriptVm record declarations in include/.
    worker = "Battle_InitializeAndRunUnitAiScript"
    ai_native = "Battle_DispatchAiVmNative"
    result = "Battle_CalculateAbilityEffectResults"
    commands = "ScriptBuiltin_RunUnitCommandLoop"
    add("turn_start", worker, 0x13C,
        [memory(4, length=0x80), memory(4, 0x11008), memory(4, length=0x38, deref=True),
         memory(base=sym["gRngState"], length=8)])
    add("turn_end", worker, 0x140)
    add("vm_op", "ScriptVm_Run", 0x1C, [memory(2, length=8, index=1)],
        [(memory(4, 0x21C), 0xFFFFFFFF, sym[ai_native])])
    add("vm_native", ai_native)
    for selector, symbol in (("select", "Battle_SelectAiActionAbilityAndPosition"),
                             ("select_unit", "Battle_SelectAiActionForTargetUnit")):
        add(selector, symbol, reads=[memory(0, 0x72, 2),
                                     memory(0, AI_LIST_OFFSET, 2 * AI_LIST_SIZE)])
    add("try_candidate", "Battle_SelectAiAbilityTargetPositionAndMarkFailure", 0x40,
        [memory(5, length=0x38)])
    add("move", "Battle_RequestAiUnitMoveOrTurn")
    add("queue", "Battle_QueueAiAbilityAction", reads=[memory(0)])
    add("resolve_start", commands, 0x107C,
        [memory(13, length=16), memory(2, length=COMMAND_CAPACITY * COMMAND_SIZE)])
    add("resolve_end", commands, 0x1080)
    # The primary call to Battle_ResolveActionWithWeaponOverride for each descriptor.
    add("command_start", "Battle_ResolveActionSequence", 0x17C)
    add("command_end", "Battle_ResolveActionSequence", 0x180)
    add("effect_start", result, reads=[memory(1, length=0x1C)],
        filters=[(memory(1, 0x18), 1, 0)])
    add("effect_end", result, 0x10AC,
        [memory(13, length=4 * 0x2C, deref=True, pointer_offset=0x14), memory(6, length=0x38)],
        [(memory(9, 0x18), 1, 0)])
    add("roll", "UnitActor_TestPercentChance", 0x24,
        filters=[(memory(13, 4), 0xFFFFFFFF, sym[result] + 0xA10)])
    add("hit_gate", result, 0xA4C, [memory(13, length=4, deref=True, pointer_offset=0x24)],
        [(memory(9, 0x18), 1, 0)])
    for name, delta in (("eligibility", 0x430), ("eligibility_retry", 0x530),
                        ("hit_chance", 0x648), ("effect_value", 0x724),
                        ("operation_preview", 0x794), ("operation_miss", 0xAF8),
                        ("operation_apply", 0xCAC), ("operation_remainder", 0xD18)):
        filters = [(memory(9, 0x18), 1, 0)]
        add(name + "_call", result, delta, [memory(13, 0x84), memory(13, 0x10)], filters)
        add(name + "_return", result, delta + 4, filters=filters)
    for index, delta in ((0, 0xE94), (3, 0x1000)):
        add(f"law_{index}", result, delta, [memory(base=sym["gMainSaveBlock"] + 0x2906, length=1)],
            [(memory(9, 0x18), 1, 0)])
    add("write_hp", "ScriptBuiltin_DispatchGameDataOperations", 0x13C4, [memory(1, 0x34, 2)])
    return labels


def integer(data: bytes, offset=0, length=4, *, signed=False) -> int:
    value = data[offset:offset + length]
    if len(value) != length:
        raise ValueError("trace has a missing or truncated RAM snapshot")
    return int.from_bytes(value, "little", signed=signed)


def signed_word(word: int) -> int:
    return word - 0x100000000 if word & 0x80000000 else word


def unit_info(data: bytes) -> dict:
    flags = integer(data, 0xA, 2)
    side = next((side for side, mask in UNIT_FLAGS.items() if flags & mask), "ally")
    return {"slot": integer(data, 4, 1), "side": side,
            "template": integer(data, 5, 1), "hp": integer(data, 0x34, 2)}


def branch_trace(trace: list[tuple[int, int, int]]) -> list[dict]:
    return [{"offset": offset, "opcode": opcode, "next": next_offset,
             "jumped": next_offset != offset + size}
            for (offset, opcode, size), (next_offset, _, _) in zip(trace, trace[1:])
            if opcode in BRANCHES]


def candidates(runtime: int, bank: int, raw: bytes) -> list[dict]:
    if bank not in (0, 1) or len(raw) != 2 * AI_LIST_SIZE:
        raise ValueError("invalid AI action list snapshot")
    base = runtime + AI_LIST_OFFSET + bank * AI_LIST_SIZE
    start = bank * AI_LIST_SIZE
    data = raw[start:start + AI_LIST_SIZE]
    pointer = integer(data)
    count = integer(data, 4, 2, signed=True)
    used = integer(data, 6, 2, signed=True)
    if not 0 <= count <= used <= 384:
        raise ValueError("invalid AI candidate counts")
    rows, seen = [], set()
    for _ in range(count):
        offset = pointer - base
        if pointer in seen or not 8 <= offset < 8 + used * AI_CANDIDATE_SIZE or (offset - 8) % AI_CANDIDATE_SIZE:
            raise ValueError("invalid AI candidate link")
        seen.add(pointer)
        rows.append({"target": integer(data, offset + 0x10),
                     "score": integer(data, offset + 0x14, signed=True),
                     "flags": integer(data, offset + 0x20),
                     "ability": integer(data, offset + 0x24, 2),
                     "hit_chance": integer(data, offset + 0x26, 2, signed=True),
                     "primary_estimate": integer(data, offset + 0x28, 2, signed=True)})
        pointer = integer(data, offset)
    return rows


def effect_records(count: int, data: bytes) -> list[dict]:
    if not 0 <= count <= 4:
        raise ValueError(f"invalid effect result count {count}")
    return [{"effect": integer(data, i + 0x28) & 15, "flags": integer(data, i),
             "chance": integer(data, i + 4), "value": integer(data, i + 8, signed=True),
             "operation": integer(data, i + 0xC)}
            for i in range(0, count * 0x2C, 0x2C)]


class Trace:
    def __init__(self, labels):
        self.labels = labels
        self.turns = []
        self.by_runtime = {}
        self.by_vm = {}
        self.units = {}
        self.sequence = {}
        self.action = None
        self.effect = None
        self.calc = None

    def consume(self, hit):
        label, frame, r = self.labels[hit["pc"]], hit["frame"], hit["regs"]
        m = [bytes.fromhex(data) for data in hit["memory"]]
        if label == "turn_start":
            actor = integer(m[0])
            self.units[actor] = unit_info(m[2])
            turn = {"frame": frame, "actor": actor, "unit": self.units[actor],
                    "tile": list(m[0][4:6]), "program": integer(m[0], 0x7E, 2),
                    "control_flags": integer(m[1]), "rng_state": f"{integer(m[3], length=8):016x}",
                    "ops": [], "native_calls": [], "selections": [], "moves": [], "actions": []}
            self.turns.append(turn)
            self.by_runtime[r[4]] = self.by_vm[r[0]] = turn
        elif label == "turn_end":
            turn = self.by_runtime.pop(r[4], None)
            if turn is not None:
                turn["branches"] = branch_trace(turn.pop("ops"))
                self.by_vm = {key: entry for key, entry in self.by_vm.items() if entry is not turn}
        elif label in ("vm_op", "vm_native"):
            turn = self.by_vm.get(r[4] if label == "vm_op" else r[0])
            if turn is not None:
                if label == "vm_op" and m[0]:
                    turn["ops"].append((r[1], m[0][0], m[0][1]))
                elif label == "vm_native":
                    turn["native_calls"].append(r[1])
                    if r[1] == 0x503:
                        for action in turn["actions"]:
                            if "resolved_frame" not in action:
                                action["cancelled"] = True
        elif label in ("select", "select_unit"):
            turn = self.by_runtime.get(r[0])
            if turn is not None:
                selection = {"selector": label, "candidates": candidates(r[0], integer(m[0], length=2), m[1]),
                             "attempts": []}
                if label == "select":
                    selection.update(sort_modes=list(r[1:3]), limit=r[3])
                else:
                    selection.update(forced_target=r[1], secondary_sort_mode=r[2])
                turn["selections"].append(selection)
        elif label == "try_candidate":
            turn = self.by_runtime.get(r[7])
            if turn is not None:
                if m[0]:
                    self.units[r[5]] = unit_info(m[0])
                if not turn["selections"]:
                    turn["selections"].append({"selector": "position", "candidates": [], "attempts": []})
                turn["selections"][-1]["attempts"].append(
                    {"target": r[5], "ability": r[6], "result": signed_word(r[0])})
        elif label in ("move", "queue"):
            turn = self.by_runtime.get(r[0])
            if turn is not None:
                if label == "move":
                    turn["moves"].append([r[1], r[2]])
                else:
                    turn["actions"].append({"ability": r[1], "tile": list(r[2:4]), "frame": frame,
                                            "actor": integer(m[0]), "effects": []})
        elif label == "resolve_start":
            self.resolve(frame, r, m)
        elif label == "command_start":
            self.action = self.sequence.get(r[2])
        elif label in ("command_end", "resolve_end"):
            self.action = self.effect = self.calc = None
            if label == "resolve_end":
                self.sequence.clear()
        elif label == "effect_start":
            actor = integer(m[0], 4)
            if self.action is not None and self.action["actor"] == actor:
                self.effect = {"frame": frame, "input": r[1], "ability": integer(m[0], 0xC, 2),
                               "target": integer(m[0], 8), "source_tile": list(m[0][0x10:0x12]),
                               "target_tile": list(m[0][0x12:0x14]),
                               "self_effect": bool(integer(m[0], 0x18) & 4), "calculations": [],
                               "rolls": [], "hit_gates": [], "law": [], "hp_writes": []}
                self.action["effects"].append(self.effect)
        elif self.effect is not None:
            effect = self.effect
            if label == "effect_end" and r[9] == effect["input"]:
                effect.update(target=r[6], results=effect_records(r[0], m[0]))
                if m[1]:
                    self.units[r[6]] = unit_info(m[1])
                self.effect = self.calc = None
            elif label == "roll":
                effect["rolls"].append({"draw": r[0], "roll": r[0] % 10000, "chance": r[4]})
            elif label == "hit_gate" and r[9] == effect["input"]:
                effect["hit_gates"].append({"chance": integer(m[0]), "passed": bool(r[0])})
            elif label.endswith("_call") and r[9] == effect["input"]:
                kind = label[:-5]
                self.calc = {"kind": kind, "function": r[2], "program_class": r[1],
                             "effect": integer(m[0])}
                if kind.startswith("operation"):
                    self.calc["value_operand"] = integer(m[1], signed=True)
            elif label.endswith("_return") and r[9] == effect["input"] and self.calc is not None:
                if self.calc["kind"] == label[:-7]:
                    self.calc["result"] = signed_word(r[0])
                    effect["calculations"].append(self.calc)
                    self.calc = None
            elif label.startswith("law_") and r[9] == effect["input"]:
                effect["law"].append({"index": integer(m[0], length=1), "function": int(label[-1]),
                                      "result": signed_word(r[0])})
            elif label == "write_hp":
                effect["hp_writes"].append({"target": r[1], "before": integer(m[0], length=2),
                                            "after": r[2] & 0xFFFF})

    def resolve(self, frame, regs, snapshots):
        self.sequence.clear()
        stack, descriptors = snapshots
        actor = integer(stack)
        if integer(stack, 12) != 0:
            return
        if not 0 <= regs[3] <= COMMAND_CAPACITY:
            raise ValueError(f"invalid action command count {regs[3]}")
        pending = [action for turn in reversed(self.turns) for action in turn["actions"]
                   if action["actor"] == actor and not action.get("cancelled")
                   and "resolved_frame" not in action]
        for offset in range(0, regs[3] * COMMAND_SIZE, COMMAND_SIZE):
            ability = integer(descriptors, offset + 0xC)
            tile = list(descriptors[offset:offset + 2])
            action = next((action for action in pending if action["ability"] == ability
                           and action["tile"] == tile), None)
            if action is not None:
                self.sequence[regs[2] + offset] = action
                action["resolved_frame"] = frame
                pending.remove(action)

    def report(self, side):
        return [turn for turn in self.turns if "branches" in turn
                and (side == "any" or turn["unit"]["side"] == side)
                and any(effect.get("results") for action in turn["actions"] for effect in action["effects"])]


def verify_checkpoint(player, ram, checkpoint, expected):
    # The golden replay already supplies sampled RAM and frame numbers.
    name = checkpoint["name"]
    frame = player.send({"cmd": "info"})["frame"]
    if frame != expected["frame"]:
        raise ValueError(f"{name}: expected frame {expected['frame']}, got {frame}")
    for field, want in expected["ram"].items():
        addr, length = smoke.peek_range(field, ram)
        got = player.send({"cmd": "read", "addr": addr, "len": length})["hex"]
        if got != want:
            raise ValueError(f"{name}: {field} expected {want}, got {got}")


def replay(movie, rom, from_state=None, save_start=None) -> Trace:
    start, end = SCENARIOS[movie]
    commands = smoke.load_movie(movie)
    golden = json.loads((smoke.MOVIES / f"{movie}.golden.json").read_text())["checkpoints"]
    ram = ram_map.build()
    with tempfile.TemporaryDirectory(prefix="ffta2-battle-lab-") as temporary:
        player = smoke.Player(rom, Path(temporary) / "replay.sav")
        try:
            if player.send({"cmd": "info"})["sha1"] != USA_SHA1:
                raise ValueError("Battle Lab requires the verified USA ROM")
            if from_state is not None:
                player.send({"cmd": "load", "path": str(from_state)})
            trace = None
            for command in commands:
                if command["cmd"] == "checkpoint":
                    name = command["name"]
                    if name == start:
                        verify_checkpoint(player, ram, command, golden[name])
                        if save_start is not None:
                            player.send({"cmd": "save", "path": str(save_start)})
                        trace = Trace(install_probes(player, symbols()))
                    elif trace is not None:
                        verify_checkpoint(player, ram, command, golden[name])
                        if name == end:
                            return trace
                elif from_state is None or trace is not None:
                    player.send(command)
                    if trace is not None:
                        batch = player.send({"cmd": "probe_hits"})
                        if batch["dropped"]:
                            raise ValueError(f"headless player dropped {batch['dropped']} probe hits")
                        for hit in batch["hits"]:
                            trace.consume(hit)
            raise ValueError(f"{movie} did not reach checkpoint {end}")
        finally:
            player.close()


def text_report(turns, units) -> str:
    def unit(address):
        info = units.get(address)
        if info is None:
            return f"unit 0x{address:08x}"
        return f"{info['side']} slot {info['slot']}"

    def tile(value):
        return f"({value[0]}, {value[1]})"

    lines = []
    for turn in turns:
        if lines:
            lines.append("")
        lines.append(f"{unit(turn['actor']).capitalize()} at {tile(turn['tile'])}, frame {turn['frame']}")
        lines.append(f"  AI ai{turn['program']:04d}.sbn, control flags 0x{turn['control_flags']:x}, "
                     f"global RNG state 0x{turn['rng_state']}")
        if turn["branches"]:
            branches = [
                f"0x{branch['offset']:x} {BRANCHES[branch['opcode']]} → 0x{branch['next']:x}"
                for branch in turn["branches"]
            ]
            lines.append("  Executed VM branches (byte offsets)")
            for start in range(0, len(branches), 4):
                lines.append("    " + " | ".join(branches[start:start + 4]))
        natives = [AI_NATIVES[native] for native in turn["native_calls"] if native in AI_NATIVES]
        if natives:
            lines.append("  AI decisions · " + " → ".join(natives))
        for selection in turn["selections"]:
            rows = selection["candidates"]
            lines.append(f"  {selection['selector'].replace('_', ' ').capitalize()} · "
                         f"{len(rows)} ranked candidates")
            for rank, candidate in enumerate(rows[:8], 1):
                flagged = selection["selector"] == "select" and candidate["flags"] & 0x108
                reason = f", filtered by flags 0x{candidate['flags']:x}" if flagged else ""
                lines.append(f"    {rank:>2}. {unit(candidate['target'])}, ability {candidate['ability']}, "
                             f"score {candidate['score']}, estimated hit {candidate['hit_chance']}%, "
                             f"primary value {candidate['primary_estimate']}{reason}")
            if len(rows) > 8:
                lines.append(f"    {len(rows) - 8} more in --json")
            results = {-2: "action unavailable (-2)", -1: "position rejected",
                       1: "move and act", 2: "act in place"}
            for attempt in selection["attempts"]:
                result = results.get(attempt["result"], f"unsuccessful ({attempt['result']})")
                lines.append(f"    Tried {unit(attempt['target'])}, ability {attempt['ability']} → {result}")
        for destination in turn["moves"]:
            lines.append(f"  Move or turn requested toward {tile(destination)}")
        for action in turn["actions"]:
            visible_effects = [effect for effect in action["effects"] if effect.get("results")]
            if not visible_effects:
                continue
            lines.append(f"  Queued ability {action['ability']} at {tile(action['tile'])} on frame "
                         f"{action['frame']}, resolved on frame {action['resolved_frame']}")
            for effect in visible_effects:
                target = unit(effect["target"])
                if effect["self_effect"]:
                    lines.append(f"    Ability {effect['ability']} self-effect on {target}")
                else:
                    lines.append(f"    Ability {effect['ability']} against {target} "
                                 f"from {tile(effect['source_tile'])} (calculation tile {tile(effect['target_tile'])})")
                for calc in effect["calculations"]:
                    if calc["kind"] in ("eligibility", "eligibility_retry", "hit_chance", "effect_value"):
                        percent = "%" if calc["kind"] == "hit_chance" else ""
                        lines.append(f"      {calc['kind'].replace('_', ' ').capitalize()} function "
                                     f"{calc['function']} → {calc['result']}{percent}")
                for roll in effect["rolls"]:
                    lines.append(f"      RNG draw {roll['draw']} → roll {roll['roll']} "
                                 f"(threshold {roll['chance'] * 100})")
                for gate in effect["hit_gates"]:
                    lines.append(f"      Hit gate at {gate['chance']}% → "
                                 + ("passed" if gate["passed"] else "failed"))
                for result in effect["results"]:
                    lines.append(f"      Effect {result['effect']} · operation {result['operation']}, "
                                 f"value {result['value']}, outcome flags 0x{result['flags']:x}")
                for hp in effect["hp_writes"]:
                    lines.append(f"      {unit(hp['target']).capitalize()} HP {hp['before']} → {hp['after']} "
                                 f"({hp['after'] - hp['before']:+d})")
                for law in effect["law"]:
                    verdict = "violation" if law["result"] else "clear"
                    lines.append(f"      Law {law['index']} function {law['function']} → "
                                 f"{verdict} ({law['result']})")
                if not effect["law"]:
                    lines.append("      Law hook unobserved for this effect")
    return "\n".join(lines)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--movie", choices=SCENARIOS, default="smoke",
                        help="smoke is the first battle; quest exercises a law violation")
    parser.add_argument("--rom", type=Path, default=smoke.default_rom())
    parser.add_argument("--side", choices=("enemy", "guest", "ally", "any"), default="enemy")
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--turn", type=int, default=1, help="1-based AI attack number for the selected side")
    selection.add_argument("--all", action="store_true", help="show every matching AI attack turn")
    states = parser.add_mutually_exclusive_group()
    states.add_argument("--from-state", type=Path, help="load this movie's saved starting checkpoint")
    states.add_argument("--save-start", type=Path, help="save the starting checkpoint for future runs")
    parser.add_argument("--json", action="store_true", help="include all captured candidates and calculations")
    args = parser.parse_args(argv)
    if args.turn < 1:
        parser.error("--turn must be at least 1")
    try:
        trace = replay(args.movie, args.rom.resolve(), args.from_state, args.save_start)
        turns = trace.report(args.side)
        if not args.all:
            turns = turns[args.turn - 1:args.turn]
        if not turns:
            raise ValueError(f"no matching AI attack turn in {args.movie} for side {args.side}")
        if args.json:
            print(json.dumps({"schema": 1, "movie": args.movie, "rom_sha1": USA_SHA1,
                              "units": trace.units, "turns": turns}, indent=2))
        else:
            print(text_report(turns, trace.units))
    except (OSError, ValueError) as error:
        parser.exit(1, f"Battle Lab: {error}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
