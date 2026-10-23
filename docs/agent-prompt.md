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
