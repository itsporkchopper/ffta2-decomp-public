# efxvm: EFX node, element and transform records

Branch agent/efxvm (worktree ffta2-decomp-worktrees.noindex/efxvm). Docs
and tools only; no src/ or config/ edits.

State (2026-11-28):
- docs/formats/efx.md specifies the 0x800/0xa00/0x700 records: curve
  descriptor, vector and colour groups, node, element (per kind),
  component block, transform, attachment and control-point groups, each
  field with its reader; bytes with no reader found are listed with ROM
  values.
- tools/ffta2efx.py decodes them (`records ID [--curves]`) and `check`
  validates layouts per kind, curve tables in the pool, ids against the
  128/128/32-slot tables and header/record id and kind; 0 failures on 421
  files; synthetic tests in tools/tests/test_ffta2efx.py.

Evidence: `python3 tools/ffta2efx.py check`; scratch scripts and dumps
under build/efxvm/ (not committed).

Open:
- 0x620 sequence-entry bodies (EfxCommand_GetEntryBodyByKind) not decoded.
- Varying bytes with no reader found (efx.md "Method and limits"), e.g.
  node +0x224 (an element id in 7343 of 7678 records).
- Handlers of node kinds 6 and 8, element 0xd2 and 0xd6, transform 3 (not
  in the ROM) traced only to their relocators.
