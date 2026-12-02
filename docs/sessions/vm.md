# Session vm: script VM disassemblers

Owner: agent `vm` (dispatched by `claude`), branch agent/vm.

Done:
- tools/scriptvm.py: ScriptVm (.sbn, btscr_all.pak) disassembler, native maps generated
  from the C dispatch chains, `pseudo` expression view, `check`
  acceptance (all 116 programs pass; 3 pc.bin ones have no name).
- docs/formats/scriptvm.md: file layout, opcode table, clients, chains.
- docs/research/spcalc.md: calc runtime, ability effect quads, SpCalc,
  hit chance, damage, critical/spread, HP operation.

- docs/research/battle-ai-scripts.md (32 AI programs, natives, table),
  docs/research/laws-quests-judges.md (laws = low000 on saved byte 370).

- tools/eventscript.py + docs/formats/eventscript.md: event opcode VM,
  185 opcodes, all 966 event scripts pass `eventscript.py check`.

Evidence: listings `python3 tools/scriptvm.py dump` (build/scripts/scriptvm/),
pseudocode `python3 tools/scriptvm.py pseudo PROGRAM [FN]`.

Reads programs through tools/ffta2fs.py (on main since round 1).

Round 2: tools/scene3denv.py + docs/formats/scene3d-environment.md (75
streams pass); ffta2fs fallback removed; laws doc has the byte-370 writer
search (none found), the violation penalties and the unnamed programs
(unreferenced debug leftovers); names list for `names` at
build/scripts/names_natives.tsv.

Next: t_mix_calc's caller; what sets saved byte 370.
