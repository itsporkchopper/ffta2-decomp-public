# Battle calculation programs (SpCalc and the calc runtime)

Hit chances, effect values and effect application are not C: they are
ScriptVm bytecode in `battle/calc/*.sbn`, run through
`BattleCalc_CallFunction`. This note reconstructs the entry points and the
main formulas. Format of the bytecode: docs/formats/scriptvm.md.

Reproduce every listing below (output under build/, not git):

    python3 tools/scriptvm.py pseudo battle/calc/h_calc.sbn 1        # one function
    python3 tools/scriptvm.py pseudo battle/calc/v_calc.sbn sub_67e0 # one helper
    python3 tools/scriptvm.py natives battlecalc                     # native names

`argN` is the Nth argument the C passes, `vN` a local, `gN` a global,
`/*0xNNN*/` the native id; offsets in `sub_XXXX` and `L_XXXX` are program
offsets. Natives named by an expression are switch cases of the dispatcher
shown by `natives` with their file:line.

## The calc runtime

`BattleCalc_AcquireRuntime` (src/main/BattleCalc_AcquireRuntime.c:9-23)
allocates one VM (16 globals, 0x100 stack words) and a task that loads five
programs into slots 0-4 (src/main/BattleCalc_LoadResourcesTask.c:15,
gBattleCalcProgramPaths = e, h, t, t_mix, v; relocs.txt 0x0211c71c-0x0211c72c).
`BattleCalc_CallFunction(q, n, id, fmt, ...)` rebinds the VM to program n
with `BattleCalc_DispatchNative`, pushes the arguments and calls function
`id` (src/main/BattleCalc_CallFunction.c:7-14); for n = 2 it first clears
the 8-word state array at q+0x60 (:12). The calc programs are reentrant
through function ids only (header entry offset 0).

Natives of the calc programs (`scriptvm.py natives battlecalc`):
`BattleCalc_DispatchNative` (src/main/BattleCalc_DispatchNative.c:14-96)
handles 4 (random u16, :21-23), 0x11 (set state: kind 0 = array slot 0-7,
kind 4 = word q+0x84, :24-34), 0x12 (get state: 0 array slot, 1 current
effect index q+0x47 (written by Battle_CalculateAbilityEffectResults.c:171),
2 whether the previous effect passed its hit gate (bit index-1 of q+0x42,
set at Battle_CalculateAbilityEffectResults.c:363; 1 for effect 0), 3 the per-target
result table q+0x3c, 4 q+0x80, 5 a bit of q+0x44 or battle flag 0x20000000,
:35-92); everything else falls to the shared GameData chain (unit
properties 0x6xx, item/ability record fields 0x9xx/0xaxx, unit data
0xbxx).

## Who calls which function

Each ability record (SystemData table 4, 52 bytes, AbilityData_GetRecord.c:5-12)
holds up to four effects of four bytes at +0x10, +0x14, +0x18, +0x1c.
`Battle_CalculateAbilityEffectResults` (src/main/Battle_CalculateAbilityEffectResults.c)
runs them in order (:175-200, stops at the first effect whose first byte is
0, :201):

| byte | program (slot) | role | call |
|---|---|---|---|
| +0 | t_calc (2) | target eligibility, 0 = skip this target | :221, retry with flags 1/2 cleared :234 |
| +1 | e_calc (0) | operation: apply, preview, failure | :275 preview, :360 miss, :393 hit, :398 remainder |
| +2 | h_calc (1) | hit chance in percent, 0 = no roll | :255 |
| +3 | v_calc (4) | effect value | :271 |

Arguments (formats in the ROM): eligibility, hit chance and value get
(source unit, target unit, ability id, preview flag); operations add the
value (:275, :393). Then:

- hit chance 0 means no roll and records a zero-hit statistic (:260-263);
  a reaction ability can force it to 0 (:288-327) or 100 (retry pass,
  :265-266); outside preview the hit gate is `hit >= 100`, or `hit != 0`
  and `UnitActor_TestPercentChance(target, hit)` (:334-349).
- value function index 2 is forced by control bit 7 (:269); when the
  preview operation reports a value channel (flags & 0xc), the value is
  scaled by the fx12 factor of the caller and clamped to -999..999
  (:276-284).
- function 0x4005 of e_calc runs after every effect, 0x4006 once at the
  end (:439, :464); hits also call function 0 of the low runtime with
  seven arguments (`BattleScript_CallEntryFunctionWithArguments`, :429-432;
  see laws-quests-judges.md).

Other fixed function ids (C callers, `grep -rn BattleCalc_CallFunction src`):

| program | id | role | caller |
|---|---|---|---|
| v_calc | 0x4000 | height-change value | Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:95 |
| v_calc | 0x4001 | tile interaction value | Battle_ProcessQueuedUnitTileInteractions.c:88, BattleMapObject_ProcessUnitTileInteractions.c:134, BattleMapObject_SelectItemByCalculation.c:7 |
| v_calc | 0x4002, 0x4003 | direct and negated value of a unit action | ScriptBuiltin_RunUnitActionCommand.c:181,186 |
| v_calc | 0x4007 | item a defeated unit drops | Battle_ResolveQueuedStateChangeResultsAndDrops.c:92, BattleVisual_RunUnitStateChangeSequence.c:99, BattleMapObject_RunUnitHideAndItemDrops.c:80, ScriptBuiltin_ProcessUnitHideAndRemovalSequence.c:53 |
| e_calc | 0x4001 | apply a tile interaction | Battle_ProcessQueuedUnitTileInteractions.c:89, BattleMapObject_ProcessUnitTileInteractions.c:135 |
| e_calc | 0x4002 | apply a value (action, height change, ability cost) | ScriptBuiltin_RunUnitActionCommand.c:197, Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:103, Battle_ApplyAbilityResourceCost.c:30 |
| e_calc | 0x11, 0x12 | value channels of the result presentation | BattleResult_BuildUnitPresentation.c:105,110 |

Program sizes (`scriptvm.py list`): e_calc 184 functions (ids 0-179
plus 0x4001, 0x4002, 0x4005, 0x4006), h_calc 57 (0-56), t_calc 43 (0-42),
t_mix_calc 101 (1-101), v_calc 105 (0-99 plus 0x4000-0x4003, 0x4007).

Ability data against the programs (sysdata entry 4, all 1149 effects):
every hit, value and operation byte names a function that exists in its
program. 67 effect slots (ability ids 662-793) carry eligibility bytes
43-101, which t_calc does not have; `ScriptVm_CallFunction` then returns 0
(ScriptVm_CallFunction.c:36-38), so those effects fail eligibility unless
`allowFailedEligibility` is set. t_mix_calc has exactly the ids 1-101 but
no C caller passes slot 3 (every `BattleCalc_CallFunction` call site uses
0, 1, 2 or 4, and nothing reads the slot-3 program pointer at battle
context +0xc488). Unproven whether t_mix_calc is used; open question.
(Counts: sysdata entry 4 read with `ffta2fs.open_rom().pak("system/rom/sysdata_rom.idx",
"system/rom/sysdata.pak").read(4)`, 52-byte records, bytes +0x10..+0x1f.)

Most used ids (effects in sysdata entry 4 using the id):

| program | id (effects) |
|---|---|
| h_calc | 1 (356), 9 (326), 7 (155), 15 (84), 12 (55), 10 (35), 6 (27), 47 (21), 11 (19), 39 (11) |
| v_calc | 0 (568), 1 (303), 96 (51), 23 (24), 49 (14), 4 (13), 6 (13), 19 (11), 2 (11), 71 (10), 24 (8), 3 (8) |

## SpCalc (battle/calc/sp_calc.sbn)

Separate from the five calc programs: battle builtin 0x16a
(`ScriptBuiltin_CallSpCalcEntry`, src/main/BattleScriptBuiltinTable.c:236)
loads sp_calc fresh (`BattleCalc_LoadSpCalcScriptVm.c:10-11`, natives =
GameData chain only), calls function 0 with one unit
(`BattleCalc_CallSpCalcEntry.c:6-7`) and frees it
(`BattleCalc_RunSpCalcProgram.c:8-12`). Function 0, from `pseudo sp_calc.sbn 0`:

    sp_calc_0(unit):
        if unit property 8 has bit 0x1, 0x4 or 0x10: return 0
        for f in (0, 1, 2, 9, 10, 11, 14, 24, 27, 29, 30, 32):
            if Unit_TestFlagSafe(unit, f): return 0
        s = saved byte 369; k = 0
        s in 16,17 -> k = 1;  18,19 -> 2;  20 -> 3
        s in 23..29 -> k = 1 if unit property 5 == s - 22
        chance = 2k + 1                    # percent
        ok = (rand16 % 10000) / 100 < chance   # sub_0830(100), native 4 = ScriptBuiltin_GetRandomU16
        if unit property 6 >= 157: ok = 0
        if saved byte 371 != 0: ok = 0
        if save flag 52 == 0: ok = 0
        return ok

Its only caller is btlprocess.sbn (`sub_3840` in `pseudo battle/btlprocess.sbn`; `grep 0x16a` over the dump): when it returns nonzero the unit plays
animations 2 and 3, a common effect, a one-time message (save flag 67),
and saved bytes 5 and 6 are each incremented up to 99. Saved byte 5 is
added to the power of weapon item 63 in v_calc (`sub_67e0`, L_77d8) and
saved byte 6 to the item+0x14 bonus of item 338 (`sub_9b30`, L_9c6c).
What the event is in game terms is unproven here.

## Hit chance (h_calc)

`h_calc` function 1, 7, 9 and
the others share two helpers. Function 1:

    hit_1(src, tgt, ability, preview):
        h = sub_5dd0(src, tgt, ability, preview, divisor=1, bonus=0)
        h = sub_4390(src, tgt, ability, preview, h)      # immunities
        if ability == 244 and tgt property 5 != sub_90d0(): h = 0
        return h

    sub_5dd0(src, tgt, ability, preview, divisor, bonus):
        h = UnitData(tgt, 0x75) + bonus
            - sum over tgt's 5 equipment items of item+0x18     # sub_7150(tgt, 4)
        h += chapter bonus: saved byte 369 = 6..10 -> +2, +4, +6, +8, +10
             when src is not a flag-0x1/0x4 unit, minus the same when tgt is not;
             369 = 23..29 -> +-2 for units whose property 5 matches
        src P-ability 855 and ability+3 != 0: +15;  P-ability 865: +5
        src flag 13: -30;  src flag 54: +30
        src flag 52, ability 799, sub_8aa0() false, an equipped item of
            type 19: +30
        tgt flag 57: -20
        h = h / divisor, clamped to 1..99
        tgt flag 2, 9, 27, 24, 17 or 34: h = 100
        if !sub_84b0(src, tgt): h = 0        # target P-ability 881: tile-distance test
        return h

`sub_4390` returns 0 when the operation byte of the current effect
(native 0xa0d) is one the target is immune to: it switches on the
operation id (13, 14, 55, 64-88, 108-113, 148, 153, ...) and tests
target flags through `sub_5490` (flags 43-59), and returns 0 for
operation 162 on a flag-20 source. Function 9 starts from 100 instead of
`sub_5dd0`; function 7 uses `sub_5600` (the status-effect variant) and
zeroes the chance for operation 79 when UnitData(tgt, 0x8b) is set.

Field meanings come from the accessors: Unit_GetProperty 5 is unit byte
+7, 6 the unit type byte (src/main/Unit_GetProperty.c:24-25), 8 the unit
flag word (:46); UnitData 0x75 is read by Unit_GetDataProperty (case
0x75). That 0x75 is the base hit or evasion term is inferred from use only.

## Effect value (v_calc)

Function 1:

    value_1(src, tgt, ability, preview):
        op = operation byte of the current effect      # sub_c2f0, 0xa0d
        v = sub_67e0(src, tgt, ability, preview, no_R = (op == 17))
        if op != 17 and sub_ba40() and ability == 112:
            v = 100 if UnitData(tgt, 0x7e) == 2 else 150
        if !preview: v = sub_92a0(v, src, ability)     # see below
        if ability == 244 and tgt property 5 != sub_c110(): v = 0
        return v

`sub_67e0` is the damage formula. `magic` = ability record +0x20 bit 3
(native 0xa13); it selects which stat pair is read:

    A = (magic ? Unit_GetProperty(src,35) : Unit_GetProperty(src,33)) * 10
        x1.2 for src P-ability 851/877/879 (physical) or 853/878/879 (magic)
        x1.5 for P-ability 869 when src HP == max HP (properties 29, 30)
        x1.5 for P-ability 855 when ability+3 != 0
        physical: x1.2 flag 10, x1.2 flag 36, x0.8 flag 37,
                  x1.8 flag 16 (or flag 49 + ability 799 + an item of type 19),
                  x1.1 ability 799 when sub_bae0() false and sub_bb80() true
        magic:    x1.2 flag 38, x0.8 flag 39
        x1.2 when sub_bb30();  at least 1
    D = (magic ? Unit_GetProperty(tgt,36) : Unit_GetProperty(tgt,34)) * 10
        x1.2 tgt P-ability 854/878/879 (magic) or 852/877/879 (physical)
        x1.5 for P-ability 869 at full HP
        x1.2 flag 15;  x1.3 flag 25 (magic) or 26 (physical)
        x1.2 flag 42 / 40;  x0.8 flag 43 / 41
    P = ability+6 (u16, native 0xa04)
        physical, P == 0 or ability 799: P = weapon item+0x13
            (weapon = Unit_GetNthWeapon(src, battle byte 0xc937));
            item 63 adds saved byte 5; P-ability 859 with exactly one
            qualifying item x1.2; no weapon: UnitData(src, 0x7c)
        P += equipment bonus sub_9b30(src, magic ? 2 : 0); P *= 10
    R = equipment bonus sub_9b30(tgt, magic ? 3 : 1) * 10, 0 when no_R
    v = (A * 25 / 100 + P) - (D * 25 / 100 + R) / 2
    v = v * (100 + chapter bonus) / 100 / 10 / 2
        (saved byte 369 = 1..5 -> +-5, 10, 15, 20, 25 by side;
         23..29 -> +-5 by unit property 5)
    x1.5 for src P-ability 855 when ability+3 != 0
    x2 when ability+0x20 bit 18 and (tgt R-ability 829 or 841, tgt flag 58,
       or saved byte 369 == 64)
    if ability+0x20 bit 28:
        facing = sub_a2b0(src, tgt)   # 0 front, 1 side?, 2 back? (tile geometry)
        facing = 2 when UnitData(tgt,0x7e) == 2 or tgt type 137/138; 0 for
        tgt P-ability 876;  then x1 (0), x1.5 (2), x2 (other)
    else x1.5
    x1.5 when saved byte 4 == 1 and src has flag-word bit 0x1
    element byte = ability+2; physical attacks with a weapon use the weapon's
        item+4 when it is 0; cleared when saved byte 369 == 35 and src is not
        a flag-0x1/0x4 unit
    element: e = sub_aa10(element byte, weapon item+0x12, src, tgt)
        2 -> /2,  0 -> x1.5,  3 -> 0,  4 -> negate (absorb)
    weapon item+0x12 == 63 with ability 799 -> negate
    clamp: 1..999, or -999..-1 when negated (re-negated for operation 17
        unless eligibility is 37)
    tgt flag 34 zeroes positive values (negative for operations 17, 18)

`sub_9b30(unit, k)` sums one equipment byte over the 5 equipped items
(k = 0 item+0x13 for items above 288, 1 item+0x14 (+ saved byte 6 for item
338), 2 item+0x15, 3 item+0x16, 4 item+0x18). `sub_a2b0` classifies the
attacker's tile against the target's facing (battle slot property 48) by
tile arithmetic; which value is front, side or back is not proven here.

`sub_92a0(v, src, ability)`, applied outside preview, is the critical hit
and the random spread (`sub_a980(n)` = `(Battle_NextRandomU16() % (100 n)) / 100`,
a number 0..n-1):

    if v == 0: return 0
    if ability == 799:
        c = 5; saved byte 369: 16 -> 6, 17/18 -> 7, 19/20 -> 8,
            23..29 -> 6 when src's property 5 matches (and src not flag 0x1/0x4)
        c += 3 for src flag 18;  c += 3 for src P-ability 868
        (native 0x34 returns 0, so the "c = 100" branch never runs)
        if sub_a980(100) < c: v = 2v; g3 = 1     # e_calc then sets 0x1800
    spread = |v / 5|
    v = v + (sub_a980(3) - 1) * sub_a980(spread + 1)   # -spread..+spread
    clamp to 1..999 (or -999..-1 for negative v)

So damage varies by up to +-20 percent and only ability 799 can
critical (x2). ability 799 is the one the code singles out throughout the
value and hit functions. It is the Attack command: its name message
(3000 + ability id, `docs/sessions/names.md`) is "Attack", and in the
emulator the guest's on-screen Attack broke a forced law 24, which low000
function 0 breaks only for ability 799 (`docs/mechanics/law.md` Q1). For
it, low000 takes the element from the equipped weapon (item +4) instead of
the ability record.

Everything multiplicative is integer arithmetic with truncation at each
step, in the order listed (`x1.2` is `v * 12 / 10`).

## Operations (e_calc)

Function 1: in preview it only reports flags 5 and
channel 1 or 17 (`sub_14c30`); otherwise HP = clamp(HP - value, 0, max)
(properties 29/30), with a minimum of 1 HP for units with event template
property 9 (native 0x41), a type-137 exception (save flag 66), unit flag
21 cleared by ability 799 with `sub_16010(src, 62)`, and the new HP is
written with native 0x645 (unit +0x34). It returns outcome flags (5, |
0x1800 when global 3 == 1, ...). The full function is
`pseudo e_calc.sbn 1`.

## Targets (t_calc)

Function 15: 0 for no target, for flags 1 or 2 (KO states?
unproven), for flag 14 unless src P-ability 866 or ability 635, and for
ability 630 on unit type 136 while save flag 53 is set; else 1. The other
42 functions are variations (`pseudo t_calc.sbn N`).

## Open questions

- t_mix_calc: loaded, never called by the C found (see above).
- Meanings of unit flags, unit properties 5/33-36, UnitData 0x75/0x7c/0x7e
  and saved bytes 4, 5, 6, 369, 371 are inferred from use; `types` owns
  the unit and SystemData typing.
- `sub_a2b0` return values (facing classes), `sub_ba40`, `sub_bb30`,
  `sub_bb80`, `sub_bae0`, `sub_8aa0` were not expanded.
