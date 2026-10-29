# mwccarm-rnd current state

- Identity mwccarm-rnd; coordinator rnd; resumed 2026-10-29.
- Full private handoff: ../mwccarm-decomp/notes/HANDOFF-mwccarm-rnd.md.
- Public agent/mwccarm-rnd: docs only; no game adoption/config/build/push.
- Private compiler repo has no remote; preserve all untracked files.
- rnd16:45 accepted task 2 reschedule side; next is neutral C copy-deletion recipe.
- Emission independent audit PASS; source 61f2ee8/proof 90f1e99; public 84aade1b landed.
- Parent 14 complete ELF pairs and 4 emitter tests PASS.
- Audit found reversed58be10 ADD/JB loadmultiple safety in saved v5.
- V5 source/pins preserved; original313 calls never hit that branch.
- Corrected v6 source 83aea60/proof c125ff9: 313 callbacks/4 merges/8 deletions,
  7 old pairs plus 10 native controls/7 modeled/3 malformed Unsupported/1 new pair.
- Boundary 11 tests and v6 three tests PASS; strict raw-bound proof PASS.
- Public b20a4805 landed: frame/tail/prepend11, allocator8, branchCFG23 sites.
- Operand order resolved by stages; private a61b233, public 37354407/077da56f landed.
- Guide plain wording belongs to integrator; full native rule in research doc.
- Private ef01b3d/public 98bddfa5: CSE siblings, 216 registrations/60 callbacks/8 chains.
- Private 78de0d1/public 47a58b75: 12 typed preserving writes, 4 fresh zeroing paths,
  26 bounded tables/362 slots closing all 60 callback LOCAL CFGs,58 helper paths.
- Private f24a9b8/public a5bfda56: four census sites,late emitters,three callbacks,
  copy-deletion distinction and independent parser-attribution evidence.
- Census 4fcca3 frame-offset expansion; 58daf3 store-to-load forwarding;
  508ce3 loop motion/conversion hoist;586c19 add/sub address folding.
- All 5 apparent unlogged reschedules were parser issues; explicit current Block
  must beat stale PCode ownership. Rnd fixed main 223e392c; 0 unexplained in sample.
- Reviewed neutral Thumb source: final rejected r2/v17 copy colors2/2, deletes513ba6;
  identical ARM source coalesces50afdd. Fresh3neutralpairs repeat positive/controls.
- Full callback semantics,upstream IR/alias/frame facts,aliased/wider writers and
  external computed effects remain open. No complete all-callers/source predictor.
- Final tools/selftest PASS on both 3.9 runs; public changes remain docs-only.
- Partial phase checkpoints preserved privately; do not repeat completed probes.
- Daemonrestart recovered; native/source audits PASS; private tests/copy-source archives29pairs.
- rnd17:19 prioritizes ARM source recipes; fixed6ordinaryARM fixtures running.
- ARMblockedcopy materialization remains open; VLA gateway reached, aliascopy absent.
- REAxrefs live worked; exported private Evidence/snapshot and closed target.
