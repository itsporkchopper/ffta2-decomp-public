# Session names (numbered names, round 2)

Branch agent/names. Owns tools/numbered.py. State on 2026-11-28:

- Population at 939f1b626: 279 cardinal, 110 code, 226 ordinal (615), plus
  1 ordinal named later and 2 related symbols outside the criterion.
  `python3 tools/numbered.py check TSV` prints the totals and exits 0 when
  every current numbered symbol has a row.
- Renamed: 159 (21 by agent types, 4 by other sessions, 134 here in seven
  config:/tools: commit pairs). Left: 459, each with a reason.
- New evidence sources used (all English table JD_message_0.pak):
  item type T = message 18018 + T (HelpWindowRuntime.c:155), ability A = 3000 + A
  (PartyMenu_BuildAbilityRows.c:120), unit type U = 1000 + U
  (UnitData_GetProperty.c:67-69), unit status bit k of property 0x27 =
  12000 + k (PartyMenu_BuildUnitFlagRows.c:36-38).
- Script call sites: build/names/pseudo/ holds `scriptvm.py pseudo` of all
  113 programs (gitignored, game content).
- Data-only units have no `match.py check`; build/names/checkunit.py runs
  matchunit's verify_data without registering (scratch, not committed).

Left on purpose (see the TSV reasons): MenuWidget entry states and result
codes, scene modes, unit flag-word bits (property 8), table 20 record 204
(reaction 846 has no name), AI filter flags 24-26, save counters 0-3,
secondary save bits 8 and 14 (several unrelated users).

Next: names outside the criterion that still carry numbers (193 Property<N>,
15 Op<N>, 13 Byte<N>, 12 Slot<N>, 8 Opcode<N>); unit status names now make
many Unit_TestFlag(unit, k) callers nameable; UnitData_GetProperty ids.
