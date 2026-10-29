---
name: running-matching-batches
description: Use when continuing the ffta2 matching decompilation as the integrator - dispatching batch agents from build/batches, handling their MATCHED/UNMATCHED reports, landing agent branches, or deciding what to run next. Also use when a batch agent reports, a land fails the SHA-1 check, or the machine slows under agent load.
---

# Running matching batches (integrator)

## Overview

The integrator keeps agents matching functions while the ROM keeps its
original SHA-1. Each agent (Claude subagent or Codex) works in its own git
worktree on its own branch; the integrator commits, lands branches on main
through the gated build, pushes, and keeps the records. The main checkout
is the integrator's and stays clean. Read `docs/HANDOFF.md` first, then
`python3 tools/status.py` (progress, landing, branches ahead of main, the
batch queue, running processes with elapsed time); rerun it to answer
"what's the state" instead of assembling git/ps output by hand.

## The loop

1. **Batches.** `python3 tools/batches_by_score.py N [--skip-batches A-B]`
   scans every unmatched function and writes `build/batches/NNN.txt` from N
   (groups: new-small, near, mid, new-mid, new-big, far, far-big), plus
   `index.txt` (batch -> group, earlier entries kept) and `scores.txt`. It
   deletes batch files >= N: pick N above every batch in use, and skip the
   batches another agent (Codex) is still working. It also writes
   `queue.txt`, the order `claim.py` hands batches out; record assignments
   made by hand with `claim.py set NNN NAME`. Sessions then take their
   next batch themselves (`claim.py next --as NAME`), so nothing waits on
   a chat message.
2. **Prioritise by bytes.** Large functions hold most of the unmatched
   bytes (2026-10-25: 47 functions >= 0x800 were 46% of them). Keep one or
   two far-big agents (one function each) running alongside near/mid ones.
3. **Dispatch.** For each batch: `python3 tools/claim.py next --as claude
   [--group G]`, `sh tools/worktree.sh bNNN`, then one
   background `Agent` with `model: "opus"`, `effort: "max"` (never fable) and the prompt
   from `docs/agent-prompt.md` (header + group variant + reply format) with
   `NNN` and `WORKTREE` filled in. Cap: 4-6 Opus agents (8 absolute max).
4. **On each report.** If the notification says the agent is "waiting on
   its own background work", `TaskStop` it. Then:
   - commit its work on its branch:
     `git -C ../ffta2-decomp-bNNN add src config && git -C ../ffta2-decomp-bNNN commit -qm "src: batch NNN"`;
   - `python3 tools/claim.py done NNN --as claude`;
   - in the agent's worktree (never the main checkout: edited records
     there block every landing's fast-forward),
     `cd ../ffta2-decomp-bNNN && python3 tools/ingest.py NNN` (batch-log
     bullet, attempts rows, warnings for unregistered "matched" names and
     asm to verify), then commit `docs/` there as `docs: record batch NNN`;
     verify asm names before adding them to `tools/asm_functions.txt`;
   - when a note is a new recipe or solves a "Still open" item, edit the
     guide (lessons only, no unverified explanations);
   - refill the slot unless the user said to stop.
5. **Land** several finished branches per build, in the background, never
   two at once: `sh tools/land.sh --push agent/bNNN agent/bMMM`. It merges
   them in the landing worktree `../ffta2-decomp-landing` (reused between
   landings, so only changed files rebuild; `delinks.txt` and the records
   merge with the union driver), runs the gated build there,
   fast-forwards main and pushes. Commit and land your own
   `docs/`/`tools/` edits the same way (work in your own worktree).
   Remove a landed agent's worktree with
   `git worktree remove ../ffta2-decomp-bNNN`, `rm ../ffta2-decomp-bNNN`
   (the symlink worktree.sh made) and delete its branch.
6. **End of round.** Fold the round's posts from
   `python3 tools/board.py all` into the guide, then `board.py clear`.
   Run `python3 tools/records.py prune` and `records.py open`. Rewrite
   HANDOFF's "Current round" for the next round and move the finished
   round's notes to `docs/history.md`; `sh tools/selftest.sh` checks the
   size budgets (merge or move text when one is over). Land those docs.
7. **Between rounds.** Small functions that failed repeatedly go to the
   permuter in the background instead of another agent:
   `python3 tools/stragglers.py` lists them, then
   `python3 tools/permute.py sweep SECS JOBS FUNC...`; port score-0 outputs
   by hand, `check`, `add`. Also rerun each whole-ROM mutation trial
   (`python3 tools/trial.py --list`, then `trial.py MUTATION -j 2`): it
   writes improved drafts to `build/trial/MUTATION/` without touching
   `src/`. Apply wins only for functions no running batch holds (`check`,
   `add` or commit, attempts row); leave risky ones as attempts leads.

## Quick reference

| Situation | Action |
|---|---|
| Changing `tools/` or the guide | `sh tools/selftest.sh` (Python 3.9 and default, doc size budgets) before committing |
| "What's the state?" | `python3 tools/status.py` |
| A far-big draft with a size gap in several places | Far-big team: `regions.py split FUNC 3`, one Opus agent per region (prompt in `docs/agent-prompt.md`), `regions.py splice`, then one whole-function agent |
| Talking to Codex sessions | `python3 tools/msg.py send codex-a "..." --as claude`; keep `msg.py wait --as claude` running in the background (Bash `run_in_background`) so a reply wakes you, and restart it after each one |
| A session sits idle, or messages "NAME has no work" (claim.py sends it automatically) | `python3 tools/claim.py list`; `claim.py set NNN NAME` for open work, or regenerate with `batches_by_score.py` above the highest batch; reply over msg.py |
| `Undefined : "_fxxx"` at link | `python3 tools/fix_undefined.py` |
| Agent says a helper needs a name | Confirm the ROM `bl` target in `match.py asm`, then add to `tools/renames.txt` |
| land.sh build fails | Read `../ffta2-decomp-land-*.log`; `match.py remove FUNC` on that branch's new entries, land again |
| land.sh cannot fast-forward main | Main checkout has local edits in landed files; clean it, then `git merge --ff-only land/TIMESTAMP` |
| Agent reports a likely hidden arg | `python3 tools/match.py args FUNC` shows it per call (`<<` rows) |
| Load average far above core count | Stop refilling slots until agents drop below the cap |

## Common mistakes

- Letting an agent work in the main checkout: its drafts then block
  fast-forwards and get swept into other commits.
- Editing `docs/attempts.tsv` or `docs/batch-log.md` by hand while agents
  also write them: use `ingest.py` reports, one writer.
- Too many agents: 11 at once took the load average past 200 on 10 cores;
  every score search stalled.
- Trusting reports: agents have called solvable patterns "open" and hill
  climbs have accepted reorders that change behaviour. Verify before
  writing anything into docs as fact.
- Committing with a co-author or attribution line, or pushing to anything
  but `origin main`.
