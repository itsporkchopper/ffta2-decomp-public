# Source quality

Worktree `../ffta2-decomp-codex-source-quality`, branch
`agent/codex-source-quality`.

- Removed the 14 tracked C drafts outside the DSD source list.
  `func_02017f20` is already `_dfix` and matches its registered assembly.
- Grouped 111 functions into 31 inferred units on this branch. C now
  owns 400 bytes of BSS and 20 bytes of initialized data through these
  units. Pad has a shared public header across 102 consumer files. The Battle
  task handles and EventScript scene state use data-only files to
  preserve the original linker placement.
- `match.py add-unit` verifies bytes, relocations, section boundaries
  and global link order. Existing units can acquire verified data ranges
  while retaining every previous ownership range. Inferred groups with
  incompatible private declarations need type reconciliation.
- The six requested dispatch tables own 4,120 bytes of read-only data
  in C. The 512 distinct callbacks have exact C types across 515 slots.
  The linker keeps the event handler alias relative to its table.
- Applied 535 scoped renames with token, AST and matching checks. A
  16-byte copy proved that `gEfxInstanceRotationOffsetSnapshotFourthWord`
  is the final word of the snapshot. The partial mesh-data overlap
  still needs a boundary audit. Evidence in `build/group-sweep/`.
- `python3 tools/configure.py --bugfix && ninja` selects
  `build/ffta2_usa_bugfix.nds`. The guarded corrections cover the
  unit-list count, a stale projection attachment, and graphics queue
  capacity. Host regression tests exercised the original and fixed
  paths. The BUGFIX ROM independently reached the title menu.

The one-instruction growth of `_dfix` moves `_ffix` four bytes. Relative
scheduler resume and yield targets and the secure-area CRC update let
the shifted ROM reach the title menu in melonDS direct boot. Its 515
dispatch slots and event alias were verified. Shifted and baseline
captures agree through frame 1903. The default SHA-1 is
`7ec7646c527be6af87e3c7ab0ed454f952842001`.

Continue grouping inferred sources, migrating owned data, naming weak
bindings and confirmed data spans, and annotating verified original bugs.
The `codex-source-quality` watcher writes to `build/group-sweep/msg-watcher.log`.
