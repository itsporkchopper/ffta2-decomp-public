# Source quality refinement

Worktree `agent/codex-source-quality-refine`, mailbox `codex-source-quality`.

- `99466c246`, `f4d1b6801` and `5d13b323b` share the unit-resource heap
  layout and file-read interfaces.
- `72ee6cc37` types six 0x28-byte BG2 preview records.
- `d2510c7cd` shares the nine 0x30-byte unit strip slots with the existing
  0x1c actor status-icon animation record.
- `24e74073d` reads the selected unit from the named center slot and
  passes the slot's unit explicitly when refreshing status icons.
- `1f6f25bcc` shares 24 queued shifts. Display uses named fields and
  Mode keeps the record-zero alias required for the ROM match.
- `c41b96d53` shares the 0x64 transition record and starter signature.
  The header and payload resolve to 0x021306d8 and 0x021306dc.
- `289e5d26a` shares the six signed strip scroll and scale words.
  Display's secondary scale pointer still links to 0x021306d0.
- `698376e5b` shares the strip presentation fields and uses named
  members for the text cache, text IDs and digit transfer addresses.
  The marker starts at +0x6d7, immediately after the presentation bytes.
- `87a7ef92b` shares the marker header, 20 marker flags, 24 collected
  units and their marks, and the four bytes at +0x76c. The five bytes
  between marker flags and collected units remain opaque.
- `b2bd0bd8e` shares the preview task pointer, strip control flags and
  callback context. The mirrored handle clear remains volatile.
- `9a87113ca` gives all 39 base-symbol sources one 0x868-byte layout.
- `19ad7622f` types scene task handles, descriptors and callbacks.
- `5cf7f76f7` shares scheduler task records, stack context and input-wait
  state. `c6ecfbc03` removes the native ABI repair for the explicit task ID.
- `9b3dd7f0e` types the overlay pre/post callbacks and the ship restart entry.
- `3540b56a3` shares EventScript task records and opcode-facing signatures.
- `63c596558` and `0fef19a97` share EventMessage task and texture types and
  register the 0x18-byte task state at 0x0212eff8 with five interior aliases.
- `04ebc8981` shares the 0x40-byte EventScript runtime record with every reader.
- `14cd52436` shares the 0x60-byte VM context and its movement path points.
- `b57f88dbb` types opcode waits and preserves the numeric animation result.

The wait pass checks 126 functions against the stock ROM and prior BUGFIX
objects. All 54 C files compile for native. The EventScript corpus check passed.
