# mwccarm-rnd current state

- Identity mwccarm-rnd; coordinator rnd; active since21:17 local 2026-10-29.
- Full private state: ../mwccarm-decomp/notes/HANDOFF-mwccarm-rnd.md.
- Public docs-only; compiler source/evidence private; preserve untracked files.
- No game probes/adoption/config/full build/push.
- Task3 closed/landed cabd6faa; narrow spill closed/landed be68f729.
- Narrow private347a1ec:4 neutral pairs,274 events,26 exact scheduler replays.
- Actual narrow Object extent vs word spill makes worst-case alias;
  source u8 alone may instead spill a promoted or anonymous word Object.
- Final-list task closed on reviewed ARM paths after main8673f6ac.
- At471d6d cached+24 can be stale; xray uses list position and count guards.
- Verified ordinary ARM rewrites retain flat order; added code raises counts,
  provided code/data classification is accurate and old list is code-only.
- Historical tiny2 private914fdf6:2 neutral pairs+2 debug compiles, false7/6
  rejection vs7/7 control. DefaultARM946E usesff; no77 expansion there.
- First decoder fix925d8632 skipped already inferred pool words.
- Native-derived zero-offset[pc] model exposed another equal-count gap;
  rnd fixed it in8673f6ac. Both regression tests now pass.
- Current helper/native-route replays retain the load and added branch,
  so the additional instruction triggers count rejection; savedtiny2 both7/7.
- Historical gap private0eb8cf6 preserved all failed assumptions/retractions.
- Stopped512 draft:28 files preserved, no execution control or compiler runs.
- Final current proof private e540389; historical gap manifests remain unchanged.
- Ordinary ARM scope only; arbitrary Thumb/data/unknown writers excluded.
- Pikmin owns optimization_level2; avoid overlap.
- REA/Ghidra used earlier; evidence private, prior target closed.
- Check messages and act on rnd priorities; no cross-turn monitoring claim.
