# Source quality

Worktree `../ffta2-decomp-codex-source-quality`, branch
`agent/codex-source-quality`.

- Removed all 14 tracked C drafts outside the DSD source list. The
  registered name at `0x02017f20` is already `_dfix`, with an assembly match.
- This branch groups 19 functions into eight inferred C units. They moved 20 bytes of
  initialized data and 92 bytes of BSS into C. The Battle task handles
  share a data-only file because their BSS and code orders differ.
  EventScript's resume index shares an aligned block with the typed
  scene state, preserving the initializer's 12-byte clear.
- `match.py add-unit` verifies bytes, relocations and proposed link order
  before replacing registrations. Main BSS ownership spans use whole
  linker words. Naming tools handle grouped sources.
- The event opcode table, generic builtin table and all four AI/battle
  native VM tables are C definitions. Together they own 4,120 bytes of
  read-only data. The 512 distinct callbacks have exact pointer types
  across 515 slots. The event handler label stays relative to the table.
- Applied 463 scoped renames with token, AST and matching checks,
  including 416 dispatcher argument and view names in the latest pass.
- `python3 tools/configure.py --bugfix && ninja` selects
  `build/ffta2_usa_bugfix.nds`. The first annotated fix removes an empty
  unit slot from the returned count. The default branch still matches.

Growing `_dfix` by an ARM NOP moves `_ffix` four bytes. The scheduler
initially restored stale addresses. Relative resume and yield targets and
the secure-area CRC update allow the shifted ROM to reach the title menu
in melonDS direct boot. The dispatch run also verified all 515 linked
slots and the event alias. Baseline and shifted screenshots and game
counters agree through frame 1903. The unshifted SHA-1 remains
`7ec7646c527be6af87e3c7ab0ed454f952842001`. Evidence is in
`build/shift/` and `build/dispatch-c/`.

Continue grouping other inferred source units, bringing their owned
storage into C, renaming weak bindings, replacing unreferenced span names
when a consumer is verified, and annotating confirmed original bugs.
