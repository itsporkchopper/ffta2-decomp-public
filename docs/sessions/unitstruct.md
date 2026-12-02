# unitstruct: shared Unit and BattleSlot record types

Branch agent/unitstruct (worktree ../ffta2-decomp-worktrees.noindex/unitstruct).

State:
- include/unit.h `Unit` (0x11c bytes, size-asserted) and include/battle_slot.h
  `BattleSlot` (0x48), fields named from the property getters.
  Types only: getter prototypes stay in each source (their types differ).
- 141 of the 147 candidate sources converted (two of them partly), every
  function in the 144 touched candidate files `match.py check` MATCH.
- Left raw on purpose: EventScript_RestoreBattleUnitsAndMapObjects pool
  index (one u8 cursor for the 0x11c and 0x14 pools), Unit_EncodeStorageReference (one cursor walks the
  0x11c and 0x14 pools), Unit_AssignNumber (u32 slot cursor reused as a
  number), Unit_FindOrCreateAndPlaceFromConfig (u32 unit used as an integer;
  its one field store is typed), PartyMenu_ApplyEquipmentSlotRemoval (loop of
  0x25 u16 from +0x44, past the equipment array),
  ScriptBuiltin_DispatchGameDataOperations (unitprops natives parses its raw
  stores).
- tools/unitprops.py reads the getter layouts from the shared headers.
- Property catalog corrections: slot ids 0x2c, 0x2d, 0x38, 0x41;
  unit flag bits 0x2, 0x8, 0x10, 0x100, 0x800, 0x2000.
- Done: pass 28 merged (main 258894802), hold batch typed.

Evidence (build/, gitignored): unitstruct/candidates.txt (list and counts),
cand.before2.tsv / cand.after.tsv (census: python3
build/unitstruct/candidates.py ROOT build/unitstruct/exclude.txt),
baseline.tsv / after.tsv (checks), remap.py (doc line remap), v/ (header
proofs).

- Not cleared, still raw: Unit_GetRecordedBattleOutcomeByte,
  Battle_SelectUnitsForFreeTiles, Unit_ClearRecord (found after the census).

Next: type those three once cleared; tools/unitprops.py natives could learn
field stores so ScriptBuiltin_DispatchGameDataOperations can be typed.
