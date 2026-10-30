# mwccarm-rnd current state

- Worktree: agent/mwccarm-rnd. Coordinator: rnd.
- Full private restart: ../mwccarm-decomp/notes/HANDOFF-mwccarm-rnd.md.
- Public changes are docs only. Compiler source and evidence stay private.
- Preserve all untracked research, including captured-01 and captured-02.
- No game matching, compilation, scoring, adoption, registration, ROM builds or pushes.
- Pikmin owns vreg/live-range/coloring source spellings; this lane owns callbacks.

Current checkpoint:
- Regional catalog, scheduling lineage and 17 callback contracts delivered.
- Latest 589910: root replay passed 146 instructions, 4 CALLs, 10 returns, 13 edges.
- Archive 49 pins, 76a1305d; review 3286e638; public snapshot adb5acbc.
- Three ordered writes to earlier q, then deletion of inner r. Current p and q
  remain; count −1. No constructor/opcode/flags copy; p payload unchanged.
- Common queries use (q,r). First destination equality bypasses both extra READ
  and bitmap; otherwise READ(p,q,r.output), then another equality bypasses bitmap.
- Only r.owner deletion invalidates locally; no independent modified-q invalidator.
- No p→q DEF/reachability proof. Dispatcher reloads same current opcode chain.
- Thumb all-eight registration does not establish a default-ARM opportunity.

Next work:
- Preflight recommends 589530 + shared 589430: 17+103 closed instructions,
  known query/delete helpers; no exact predicate already completed.
- Bind helper ABI/effects rather than assuming it is already semantically modeled.
- Exclude other helper callers 589610/589620 until separately scoped.
- 58d3b0 still reaches recursive 589d70. Full shift-chain prediction remains open.
- Ordinary ARM fallback: 587ee0, corrected 393 instructions and nine-slot table.
- Deferred 537570: no accepted native bound, purpose/ownership unknown.

Retained findings:
- 589630 306a91ad: current fields rewritten, earlier q deleted, new opcode reloaded.
- 588300 d9e2cda8: conditional store-value/base bitmap bypass and selected metadata.
- 58db80 can delete current and return zero; dispatcher advances without changed.
- 586e60 adds one PCode; 588fe0 adds two. Count effects are callback-specific.
- 58ca10 requires C08, absent retained ARM946 defaults; no default opportunity claimed.
- Signed Block+0x28 count differs from weight+0x24; historical 43 births unresolved.
- Source/IR/alias/bitmap/liveness/frame/spill/lifetime and wider writers remain open.
- Static evidence only: no new targets, models, fixtures, runtime positives or C recipes.
- Prior narrow-spill/final-list/CSE work is closed; stopped512 never compiled.
- Check messages regularly and before idle; broader task 2 remains incomplete.
