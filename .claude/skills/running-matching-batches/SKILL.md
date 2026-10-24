---
name: running-matching-batches
description: Use when continuing the ffta2 matching decompilation as the integrator - dispatching batch agents from build/batches, handling their MATCHED/UNMATCHED reports, rebuilding and committing matches, or deciding what to run next. Also use when a batch agent reports, a build fails the SHA-1 check, or the machine slows under agent load.
---

# Running matching batches (integrator)

## Overview

The integrator keeps background agents matching functions while the ROM
keeps its original SHA-1. Agents only write `src/` drafts and register
matches; the integrator builds, commits, pushes, and feeds lessons back into
`docs/matching-guide.md`. Read `docs/HANDOFF.md` first for current state.

## The loop

1. **Batches.** `python3 tools/batches_by_score.py N` scans every unmatched
   function and writes `build/batches/NNN.txt` from N (groups: new-small,
   near, mid, new-mid, new-big, far, far-big), plus `index.txt` (batch ->
   group) and `scores.txt`. It deletes batch files >= N, so pick an N above
   any batch an agent is still working on.
2. **Dispatch.** One background `Agent` per batch, `model: "opus"` (never
   fable), prompt from `docs/agent-prompt.md` (header + group variant +
   reply format). Cap: 4-6 Opus agents (8 absolute max).
3. **On each report.** Append the NOTES to `docs/batch-log.md` as a
   `- Batch NNN (group, matched/total): ...` bullet; when a note is a new
   recipe or solves a "Still open" item, also edit the matching section of
   `docs/matching-guide.md` (lessons only, no unverified explanations).
   Add or replace one line per UNMATCHED function in `docs/attempts.tsv`
   (func, date, score, scorer v2, batch, what is left and what was tried). If
   the notification says the agent is "waiting on its own background work",
   `TaskStop` it. Add reported ASM functions to `tools/asm_functions.txt`.
   Refill the slot unless the user said to stop.
4. **Integrate** several finished batches per build, in the background,
   never two builds at once:

```
find src -name "* *" -delete; (sh tools/integrate.sh || sh tools/integrate.sh) && git add -A && (git diff --cached --quiet || git commit -qm "src: match batches A, B, C") && git push -q origin main
```

   Commit your own `tools/` and `docs/` edits separately before starting
   a build (`git add tools docs && git commit -qm "tools: ..."`); the
   chain's `git add -A` would otherwise sweep them into the src commit.

5. **End of round.** Run one more build after the last agent reports: the
   final `git add -A` of a build also commits registrations made while it
   ran, which no build has verified yet. Fold the round's posts from
   `python3 tools/board.py all` into the guide, then `board.py clear`.
   Update HANDOFF progress, then run
   `python3 tools/records.py prune` (drops matched rows from
   `docs/attempts.tsv`) and `python3 tools/records.py open` (matched names
   still listed under the guide's "Still open"; edit those items).

## Quick reference

| Situation | Action |
|---|---|
| `Undefined : "_fxxx"` at link | `python3 tools/fix_undefined.py` |
| Agent says a helper needs a name | Confirm the ROM `bl` target in `match.py asm`, then add to `tools/renames.txt` |
| SHA-1 mismatch | `python3 tools/match.py remove FUNC` on that batch's new entries until it returns |
| Score-4-or-less stragglers | `python3 tools/search.py FUNC` first; then `python3 tools/permute.py sweep SECS JOBS FUNC...`, port score-0 outputs by hand, `check`, `add` |
| Agent reports a likely hidden arg | `python3 tools/match.py args FUNC` shows it per call (`<<` rows) |
| Load average far above core count | Stop refilling slots until agents drop below the cap |

## Common mistakes

- `git commit -a` while agents run: commits `delinks.txt` registrations
  without their new source files. Always `git add -A` after a passing build.
- Chaining a commit after a pipe: `integrate.sh` must gate the commit; it
  exits non-zero unless the OK SHA-1 line printed.
- Too many agents: 11 at once took the load average past 200 on 10 cores;
  every score search stalled.
- Trusting reports: agents have called solvable patterns "open" and hill
  climbs have accepted reorders that change behaviour. Verify before
  writing anything into docs as fact.
- Committing with a co-author or attribution line, or pushing to anything
  but `origin main`.
