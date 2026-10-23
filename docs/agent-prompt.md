# Batch agent prompt

Dispatch prompt for one matching batch (background agent, sonnet). Replace
`NNN` with the batch number. See `docs/HANDOFF.md` for the loop around it.

```
You are matching functions for a matching decompilation of a Nintendo DS game in /Users/jocole/misc-repos/ffta2-decomp (local repo; the user owns the ROM). Work only from that directory.

First read docs/matching-guide.md completely, including "Lessons from earlier batches". Key rules: write one C file per function under src/<module>/, use only `python3 tools/match.py info|asm|check|score|add`, register with `add` only after `check` prints MATCH (add re-verifies), never run ninja/configure/dsd/git, never edit config/ or tools/, never use inline asm, put no game text or asset bytes in sources. Shared headers in include/ may be used if present. Do not run tools/permute.py. Keep variant/scratch files out of src/ (use a scratch directory outside the repo).

Your batch is build/batches/NNN.txt (name, address, size, mode per line). Work in address order. If src/<module>/<FUNC>.c already exists unregistered, it is a prior draft: read it and iterate from it. Look at already-matched files in the same module for struct layouts of shared globals. Attempt EVERY function, including large ones; give them a real effort (write the whole function, then iterate on the diff). Move on only after several honest attempts. Skip only clearly hand-written assembly and label it "asm". Leave the best draft of an unmatched function in src/ unregistered. Do not leave background processes running when you reply.

When finished, reply with ONLY:
MATCHED: <names>
UNMATCHED: <name - one-line reason>, ...
ASM: <names>
NOTES: <at most 3 lines of reusable lessons>
```

## Near-miss variant (second pass)

For batches built by `tools/batches_by_score.py` from existing drafts
(groups `near`, `mid`, `far`), use the prompt above with this paragraph
added after the batch line:

```
Every function in this batch already has an unregistered draft in src/ that does not match yet. Start each one with `python3 tools/match.py score FUNC` and `check FUNC` to see the remaining diff. First run a pragma-subset sweep (every combination of up to 3 of `#pragma opt_lifetimes off`, `opt_propagation off`, `opt_common_subs off`, `opt_loop_invariants off`, `opt_strength_reduction off`), then a declaration-order and statement-order search, each variant scored with `match.py score FUNC variant.c` and written to a unique scratch file name. Also re-read the draft against the guide's lessons (hidden pass-through args, goto-cond loops, abs_ pool constants, neighbour-symbol pool entries, switch spellings). If the remaining diff is one of the open patterns in docs/HANDOFF.md ("Still open"), say so and move on after a few minutes. Keep the lowest-scoring version in src/.
```
