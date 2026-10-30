# mwccarm-rnd current state

- Worktree: agent/mwccarm-rnd. Coordinator: rnd.
- Full private restart: ../mwccarm-decomp/notes/HANDOFF-mwccarm-rnd.md.
- Public changes are docs only. Compiler source and evidence stay private.
- Preserve all untracked research, including captured-01 and captured-02.
- No game matching, compilation, scoring, adoption, registration, ROM builds or pushes.
- Pikmin owns vreg/live-range/coloring source spellings; this lane owns callbacks.

Current checkpoint:
- Regional catalog, scheduling lineage and 16 callback contracts delivered.
- New 589630: 118 instructions, 3 CALLs, 9 returns, 11 edges; root replay passed.
- Context: Thumb descriptors/registration/new-opcode chains and query/delete/
  bitmap/dispatcher anchors passed. Exact public/root replay passed;
  archive 47 pins, 6191ebfe; review fac5bc8c; public snapshot 828116b8.
- Four ordered current-node writes (opcode/source/association/count), then delete
  earlier q. Current p and nested r remain; count −1; no constructor.
- Only q.owner deletion invalidates scheduled bit 8; no separate p.owner writer.
- Signed/wrapping count tests do not prove individual shift ranges. Queries end q.
- Success dispatcher reloads p's new opcode; its new chain is used.
- Thumb all-eight registration does not establish a default-ARM opportunity.

Next work:
- 589910 has a written finite plan: 146 closed instructions, known helpers,
  Thumb ASR/LSR descriptors. Body not started; finish 589630 publication first.
- Deferred 537570: no accepted native bound, purpose/ownership unknown.
- 589d70: 694 instructions, unresolved recursive numeric semantics.

Retained findings:
- 588300 d9e2cda8: corrected 163-body, conditional store-value/base bitmap bypass,
  selected 501410 after associations, current-only deletion, net-zero count.
- 58db80 can delete current and return zero; dispatcher advances without changed.
- 586e60 adds one PCode; 588fe0 adds two. Count effects are callback-specific.
- 58ca10 requires C08, absent retained ARM946 defaults; no default opportunity claimed.
- Signed Block+0x28 count differs from weight+0x24; historical 43 births unresolved.
- Source/IR/alias/bitmap/liveness/frame/spill/lifetime and wider writers remain open.
- Static evidence only: no new targets, models, fixtures, runtime positives or C recipes.
- Prior narrow-spill/final-list/CSE investigations are closed; stopped512 never compiled.
- Check messages regularly and before idle; broader task 2 remains incomplete.
