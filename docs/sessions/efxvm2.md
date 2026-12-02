# efxvm2: EFX sequence-command entries (0x620)

Branch agent/efxvm2 (worktree ffta2-decomp-worktrees.noindex/efxvm2). Docs
and tools only; no src/ or config/ edits.

State (2026-11-28):
- docs/formats/efx.md specifies the 0x620 entry (common part, kind 1 node
  activation, kind 2 timed events with the 0x34-byte event record and the
  opcode table) and the 0x610 header bytes and transform ids, each field
  with its reader.
- tools/ffta2efx.py decodes entries (`records ID`) and `check` validates
  kinds, header/entry consistency, sequence/command/slot ranges and
  presence in the file, kind-1 node and element ids, event slots and
  trigger-tick order; 0 failures on 421 files.
- tools/offscan.py: ARM loads of a structure displacement (used for node
  +0x224: no node reader found in ARM code).

Evidence: `python3 tools/ffta2efx.py check`; `python3 tools/offscan.py
0x224 --width 2`; scratch under build/efxvm2/.

Open:
- Node +0x224: Thumb code and register-offset loads not scanned; not
  watched in the player.
- Timed-event bytes with no reader that vary: opcode 22 byte 4, opcode
  0x2b byte 10.
