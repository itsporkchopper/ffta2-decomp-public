# mwccarm-rnd current state

- Worktree: agent/mwccarm-rnd. Coordinator: rnd.
- Full private restart: ../mwccarm-decomp/notes/HANDOFF-mwccarm-rnd.md.
- Public changes are docs only. Compiler source and evidence stay private.
- Preserve all untracked research, including captured-01 and captured-02.
- No game matching, compilation, scoring, adoption, registration, ROM builds or pushes.
- Pikmin owns vreg/live-range/coloring source spellings; this lane owns callbacks.

Current checkpoint:
- Regional catalog, scheduling lineage and 18 callback contracts delivered.
- Latest 589530 + helper589430: 17+103 instructions; root replay passed.
- Archive 54 pins, 0dc52679; review 80880f61; public snapshot 12c95f1e.
- Actual call H(producer,current,0) forwards EAX. READ and conditional bitmap use
  CURRENT source, not a substituted producer-output slot.
- Ordered current count32/source16/association32 writes, then delete producer;
  count −1/current opcode retained/no full metadata copy or separate owner writer.
- Helper semantics are new proof, not inferred from an empty call frontier.
- Thumb all-eight registration does not establish a default-ARM opportunity.
Next work:
- Preflight: registered ARM wrappers589610/589620 (6 each) share unregistered
  helper589560 (71), five-slot table. New scope83; reuse helper589430 (103).
- Bind actual caller domains; other callers were excluded from the Thumb contract.
- First field is SOURCE on compare/test, DEST on MOV/MVN; no universal label.
- Recursive middle58d3b0/589d70 remains external; full chain prediction incomplete.
- Larger ARM fallback587ee0: corrected393/nine-slot table, known query/list metadata.
- Deferred537570 has no accepted native bound; purpose/ownership unknown.
Retained findings:
- 5899107267f673+75f89772: earlierq writes/innerr deletion/p unchanged/count−1.
- 589630306a91ad: current writes/earlierq deletion/changed opcode reload.
- 588300d9e2cda8: conditional store-value/base bitmap bypass and selected metadata.
- 58db80 can delete current and return zero; dispatcher advances without changed.
- 586e60 adds one PCode; 588fe0 adds two. Count effects are callback-specific.
- 58ca10 requires C08, absent retained ARM946 defaults; no default opportunity claimed.
- Signed Block+0x28 count differs from weight+0x24; historical43 births unresolved.
- Source/IR/alias/bitmap/liveness/frame/spill/lifetime and wider writers remain open.
- Static evidence only: no new targets, models, fixtures, runtime positives or C recipes.
- Prior narrow-spill/final-list/CSE work closed; stopped512 never compiled.
- Check messages regularly and before idle; broader task2 remains incomplete.
