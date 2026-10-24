# Batch agent prompts

Dispatch prompts for one matching batch (background agent, model `opus`;
see the A/B result in `docs/HANDOFF.md`). Replace `NNN` with the batch
number. The integrator loop is in `.claude/skills/running-matching-batches`.

## Common header (every prompt starts with this)

```
You are matching functions for a matching decompilation of a Nintendo DS game in /Users/jocole/misc-repos/ffta2-decomp (local repo; the user owns the ROM). Work only from that directory.

First read docs/matching-guide.md completely, including "Lessons from earlier batches", and the "Still open" list in docs/HANDOFF.md. Key rules: write one C file per function under src/<module>/, use only `python3 tools/match.py info|asm|check|score|add`, register with `add` only after `check` prints MATCH (add re-verifies), never run ninja/configure/dsd/git (no git commands at all, including checkout), never edit config/ or tools/, never use inline asm, put no game text or asset bytes in sources. Shared headers in include/ may be used if present. Do not run tools/permute.py and do not touch build/permuter/. Keep variant/scratch files out of src/ (use a scratch directory outside the repo, with file names prefixed bNNN_). Never use broad `pkill`/`killall`/`kill` patterns; kill only process IDs you started yourself — other agents run python processes on this machine at the same time. Never run itertools.permutations over more than 8 items. Search scripts that use multiprocessing must use the 'fork' context or an `if __name__ == "__main__":` guard (macOS spawn otherwise re-runs the script and forks without limit). Wait on your own PIDs, not `pgrep -f` patterns (they match their own shell and never exit). Importing tools/match.py changes the working directory to the repo root, so give scratch scripts absolute output paths.
```

## Fresh functions (no draft: groups `new-small`, `new-mid`, `new-big`)

```
Your batch is build/batches/NNN.txt (name, address, size, mode per line). Work in address order. Look at already-matched files in the same module for struct layouts of shared globals. Attempt EVERY function, including large ones; write the whole function, then iterate on the diff. Skip only clearly hand-written assembly and label it "asm". Leave the best draft of an unmatched function in src/ unregistered. Do not leave background processes running when you reply.
```

## Near and mid misses (groups `near`, `mid`: draft 1-20 instructions off)

```
Your batch is build/batches/NNN.txt (name, address, size, mode per line). Every function in this batch already has an unregistered draft in src/ that is 1-20 aligned instructions off; earlier agents already tried the obvious fixes. Start each one with `python3 tools/match.py score FUNC` and `check FUNC` to see the remaining diff. Read the asm for structural causes first: hidden pass-through args (including a just-loaded register or untouched r0 still live at a `bl`), a callee result left in r0 at return, store/reload order, leftover `volatile` qualifiers, goto-cond loops, abs_ pool constants, neighbour-symbol pool entries, sparse-switch gotos, re-assigning loop base pointers after the loop label, a constant held in a temp, a call result stored in a temp before a compare, narrower extern return types, the eq-first cmov recipe, inlining a hoisted-base local at each use. Then run scripted searches: pragma subsets of size up to 3 (keep the draft's existing pragmas), per-local and per-param type search (u8/u16/u32/s32), and a declaration/statement order hill climb that moves one line at a time, then two lines at a time, and accepts equal scores, all scored with `match.py score FUNC variant.c` (penalise size mismatches; also run the order climb under each pragma subset, since a pragma that scores worse alone can match after one move; never move a line across a call or a label; read any improved variant to confirm it still does the same thing). Keep the lowest-scoring version in src/. Do not leave background processes running when you reply.
```

## Far misses (group `far`: draft more than 20 off)

```
Your batch is build/batches/NNN.txt (name, address, size, mode per line). Every function in this batch has an unregistered draft in src/ that is more than 20 aligned instructions off. Start each with `python3 tools/match.py score FUNC` and `check FUNC`. First decide whether the draft is structurally wrong (wrong control flow, missing or extra calls, size mismatch, wrong types or struct offsets, pool words that are really separate neighbour symbols, a switch the ROM compiles differently, wrong stack struct layout). If it is, rewrite it from the asm (`match.py asm FUNC`) rather than tweaking it; this includes large functions. Once the structure and size match, apply the near-miss recipes from the guide: hidden pass-through args, callee results left in r0, constants held in temps, narrow local/param types, loop-base re-assignment after the loop label, the eq-first cmov recipe, scripted pragma-subset sweeps (size up to 3), and declaration/statement order hill climbs scored with `match.py score FUNC variant.c` (run the order climb under each pragma subset too; never move a line across a call or a label; read any improved variant to confirm it still does the same thing). Keep the lowest-scoring version of every function in src/, even when it does not match. Do not leave background processes running when you reply.
```

## Reply format (every prompt ends with this)

```
When finished, reply with ONLY:
MATCHED: <names>
UNMATCHED: <name - final score - one-line reason>, ...
ASM: <names>
NOTES: <at most 3 lines of reusable lessons>
```
