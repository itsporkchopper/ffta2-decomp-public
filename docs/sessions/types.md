# Session types: SystemData record types

Branch agent/types (worktree ffta2-decomp-worktrees.noindex/types), based
on agent/codex-source-quality 939f1b626. Owns include/system_data.h and
the record headers item_data.h, ability_data.h, unit_data.h,
entry_data.h, auction_data.h and world_map_data.h.

State:
- All 40 record accessors of the 38 typed tables, plus the SystemData
  loader, use the shared types. Format, catalog and field evidence:
  docs/formats/system-data.md.
- 355 sources that call an accessor or the loader were checked; all
  MATCH (list and results in build/types/final_check.tsv, shared build/).
- Numbered names: 279 cardinal and 110 code names, 21 renamed through
  tools/rename.py.
- tools/rename.py and tools/integrate.sh rewrite include/ too, because
  headers now declare accessor prototypes.

Open:
- Tables 22, 23 and 38-43 have no loader in matched code; tables 38-43
  have the sizes of tables 10-15 with different bytes.
- What table 20 records 0-179 hold.
- Family names follow our accessors; renaming these families is outside
  the numbered-name scope.
- Callers outside the accessor users still use local views of these
  records, for example unit and battle state that copies them.

Next: type the remaining record users found by grepping for the
accessors' old local view names; name the unk_ fields as matched
readers appear.
