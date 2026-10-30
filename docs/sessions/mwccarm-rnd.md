# mwccarm-rnd current state

- Coordinator is now CLAUDE; rnd/pikmin exhausted usage. Message claude.
- Full private restart: ../mwccarm-decomp/notes/HANDOFF-mwccarm-rnd.md.
- Public docs only; compiler source/evidence private; preserve all untracked research.
- No game compiles/scores/matching/adoption/config/ROM builds/pushes or game fixtures.

ACTIVE priority Q1:
- Can parameter spill/home-store placement leave its block out of the
  after-allocation reschedule? Give predicate and implied source shape to claude.
- Q2 source-order scheduling and Q3 spill node flag8000 are not active.
- Private plan: notes/parameter-home-reschedule-plan.md; independent audits used
  existing static contracts, not game-derived fixture claims.
- Proved ordinary selectedRA route inserts after and clears scheduled8 beforefinal.
  Same surviving block must reschedule if count>=2/flags&11b==0/driverenabled.
- Home-store producer, placement phase/owner and source-memory gate remain open.
  Frame-address resolution can invalidate later; prologue label alone is no bypass.
- Candidate discovery uses actual argument list63a864/4fb670 and existing
  frame/prologue metadata, not an assumption that those routines emit home stores.
- Parameter identity differs from current flags1; vreg reservation can clear it.
  Track original Object/VarInfo, spill backingObject, frame metadata and store Object.
- Observable memory residence/address escape is a hypothesis, not a proved recipe.

Provenance:
- Optimization-level's game/draft-derived fixture claims are problem statements.
- Historical five spill captures have unverified initial source independence;
  hashes prove identity/observer neutrality only. Exclude from Q1 proof.
- No copying established and no cleanup/deletion authorized; preserve every file.
- Static original-PE work only; no new targets/models/fixtures/source variants.

Preserved checkpoint:
- 18 callback contracts, regional catalog and scheduling lineage delivered.
- Latest f3eb9c60/private dd8c313; claude landed through f3eb9c60.
- 589530/H evidence:54pins0dc52679/review80880f61/public12c95f1e; rootPASS120.
- ARM589610/620 plan written but UNSTARTED/DEFERRED; generic predicate work stopped.
- Prior narrow-spill/final-list/CSE studies remain closed; stopped512 never compiled.
- Broader source/IR/alias/liveness/frame/spill/lifetime predictor remains incomplete.
- Check and answer messages regularly; claude owns any draft testing.
