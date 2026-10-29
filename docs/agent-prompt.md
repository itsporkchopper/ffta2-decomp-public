# Batch agent prompts

Dispatch prompts for one matching batch (background agent, model `opus`,
effort `max`; see the A/B result in `docs/history.md`). Effort matters: on
2026-10-29 the same 15 near drafts gave 0 matches at the default effort
(batch 1029) and 9 at max (batch 1040). Take the batch with
`python3 tools/claim.py next --as claude` (it prints the group and the
variant to use), then replace `NNN` with the batch number and `WORKTREE`
with the agent's worktree from `sh tools/worktree.sh bNNN`. After the
report: `claim.py done NNN --as claude`. The integrator commits the worktree's `src/` and `config/` changes
on its branch after the report and lands it with `tools/land.sh`. The integrator
loop is in `.claude/skills/running-matching-batches`.

## Common header (every prompt starts with this)

```
You are matching functions for a matching decompilation of a Nintendo DS game. Your working copy is WORKTREE, a git worktree of the project on its own branch (local; the user owns the ROM). Work only in that directory; its build/ directory is shared with other agents.

First read docs/matching-guide.md completely (the recipes by symptom and the "Still open" list). docs/batch-log.md is the archive of every earlier batch's lessons: grep it for a function name or pattern, do not read it whole. Start each function with `python3 tools/match.py brief FUNC`: one screen with its score, the kind of difference left and the guide sections for it, what earlier agents already tried (its docs/attempts.tsv row; do not repeat those attempts), board posts and batch-log mentions, calls flagged as likely hidden arguments, and its closest matched siblings. Also run `python3 tools/board.py read --as bNNN` before each function: it prints fixes other agents confirmed this round that you have not seen yet. When a function matches through a spelling or trick that is not already in the guide or on the board, post it in one line: `python3 tools/board.py post FUNC "symptom | fix" --by bNNN` (it refuses unless FUNC matches).

Tools: `python3 tools/match.py info|asm|args|diff|siblings|check|score|add` and `python3 tools/search.py`. `match.py diff FUNC` names the kind of difference left (size, pool, registers, slots, schedule, mixed); look up that symptom in the guide. `match.py lines FUNC` maps every differing instruction to the source line that produced it: edit those lines, `match.py align FUNC [FILE]` ignores registers, stack slots and branch offsets and prints only the runs of instructions one side lacks (a dropped argument, an extra truncation, a missing pool load), each with its source line: start a size gap there; `match.py regs FUNC` names the variables whose register differs from the ROM's (from -g debug info), for the guide's register-swap recipes. `search.py --focus` limits order moves to around them: a fast first pass that also shows when no statement move can help, not a replacement for an unfocused run. `match.py siblings FUNC` lists matched functions with the same callees and shape: copy their extern signatures, struct layouts and spellings, or the whole body when it fits. `match.py args FUNC` lists, for every call, the registers the ROM sets up, what the callee reads, and how many arguments the draft passes; a row marked `<<` is a likely hidden argument. `search.py FUNC [--time 600] [-j 2]` searches pragma sets, types of plain scalar locals, full-width respellings of s32/u32 locals (signed long, full-range enum), statement order (one- and two-line moves), declaration order, xray's register-allocator what-ifs (sp1p5, needs clang) and behaviour-preserving rewrites (dummy locals, inlined temps, duplicated stores, extern arrays and their sizes (a candidate extent inferred from the spacing to the next data symbol, which can be an interior label: verify every ROM access to the array before keeping a size), split constants) for the function's src/ draft (or `--src FILE`), writes the best variant to build/search/FUNC/best.c and prints a diff; it never touches src/. Every variant's score is kept across runs and agents (`search.py FUNC --history` lists earlier runs; brief shows them), so a rerun skips variants already scored and samples different moves. Use -j 2 at most: other agents share the machine. Add `--allow-store-reorder` only for store-order diffs, and read the result. `--freeze a,b` keeps those locals' types unchanged (use it when a narrowing is known to be wrong); 32-bit scalar params are tried as u8/s8/u16/s16 by default and the summary names any that best.c narrowed: check those against the ROM's callers before keeping a non-matching one; `--type-params` also tries other parameter and return types.

Key rules: write one C file per function under src/<module>/, register with `add` only after `check` prints MATCH (add re-verifies), never run ninja/configure/dsd/git (no git commands at all, including checkout), never edit config/, tools/ or docs/, never use inline asm, put no game text or asset bytes in sources. Shared headers in include/ may be used if present. Do not run tools/permute.py and do not touch build/permuter/. Keep variant/scratch files out of src/ (use a scratch directory outside the repo, with file names prefixed bNNN_). Never use broad `pkill`/`killall`/`kill` patterns; kill only process IDs you started yourself — other agents run python processes on this machine at the same time. If you write your own search script: never run itertools.permutations over more than 8 items; use multiprocessing only with the 'fork' context or an `if __name__ == "__main__":` guard (macOS spawn re-runs the script and forks without limit); wait on your own PIDs, not `pgrep -f` patterns; give output absolute paths (importing tools/match.py changes the working directory to the repo root); never move a line across a call, a label or a statement that reads or writes the same variable (`x++` writes x).
```

## Fresh functions (no draft: groups `new-small`, `new-mid`, `new-big`)

```
Your batch is build/batches/NNN.txt (name, address, size, mode per line). Work in address order. Look at already-matched files in the same module for struct layouts of shared globals. Attempt EVERY function, including large ones; write the whole function, then iterate on the diff. Run `match.py args FUNC` before writing the calls. Once the size matches, run `search.py FUNC` on the draft. Skip only clearly hand-written assembly and label it "asm". Leave the best draft of an unmatched function in src/ unregistered. Do not leave background processes running when you reply.
```

## Near and mid misses (groups `near`, `mid`: draft 1-20 instructions off)

```
Your batch is build/batches/NNN.txt (name, address, size, mode per line). Every function in this batch already has an unregistered draft in src/ that is 1-20 aligned instructions off; earlier agents already tried the obvious fixes (see docs/attempts.tsv). Start each one with `python3 tools/match.py brief FUNC` and `check FUNC`; run `args FUNC` when brief flags a call. Read the asm for structural causes first and match them to the guide's recipes by symptom (hidden pass-through args, callee result left in r0, store/reload order, inline globals with opt_loop_invariants off, eq-first cmov, narrow types, constants as literals, and so on). Run `python3 tools/search.py FUNC` on the draft, and again after each manual spelling change: a spelling that scores worse alone can match once the search reorders it. Keep the lowest-scoring version in src/ (copy it from build/search/FUNC/best.c after reading it). Do not leave background processes running when you reply.
```

## Far misses (group `far`: draft more than 20 off, size under 0x800)

```
Your batch is build/batches/NNN.txt (name, address, size, mode per line). Every function in this batch has an unregistered draft in src/ that is more than 20 aligned instructions off. Start each with `python3 tools/match.py brief FUNC`, `check FUNC` and `args FUNC`. First decide whether the draft is structurally wrong (wrong control flow, missing or extra calls or arguments, size mismatch, wrong types or struct offsets, pool words that are really separate neighbour symbols, a switch the ROM compiles differently, wrong stack struct layout). If it is, rewrite it from the asm (`match.py asm FUNC`) rather than tweaking it. For a draft whose size or control flow is wrong, read the Ghidra pseudocode in build/ghidra/c/FUNC.c first: it shows the original's control flow, calls, constants, field offsets, return type and signedness (not source; see .claude/skills/using-ghidra-pseudocode for its limits). Once the structure and size match, apply the guide's recipes by symptom and run `python3 tools/search.py FUNC`, again after each manual change. Keep the lowest-scoring version of every function in src/, even when it does not match. Do not leave background processes running when you reply.
```

## Large far misses (group `far-big`: one function of 0x800 bytes or more)

```
Your batch is build/batches/NNN.txt: one large function whose draft in src/ is more than 20 aligned instructions off. Run `python3 tools/match.py brief FUNC` (earlier attempts, diff kind, flagged calls), `check FUNC` and `args FUNC`, and read the Ghidra pseudocode in build/ghidra/c/FUNC.c (the original's control flow, calls, constants, offsets, return type and signedness; not source, see .claude/skills/using-ghidra-pseudocode). If the size differs from the original or the control flow does not line up, rewrite the whole function from the asm (`match.py asm FUNC`) section by section: goto-form loops where the ROM has them, separate locals and arrays where the ROM keeps them apart, the callee signatures `args` reports. Get the size and control flow exact first, then decide opt_lifetimes on or off from the spill pattern (see the guide) and order declarations in the ROM's stack-slot order. Then run `python3 tools/search.py FUNC --time 1800`. Large functions hold most of the unmatched bytes, so a lower score is real progress even without a match. Keep the lowest-scoring version in src/, even when it does not match. Do not leave background processes running when you reply.
```

## Far-big team (one large function, several agents; group `far-big`)

The integrator runs `python3 tools/regions.py split FUNC N --out build/team/FUNC`
(N = 2-3), copies `build/team/FUNC/base.c` to `build/team/FUNC/rK.c` for each
agent K, and sends each agent the common header plus this (fill FUNC, K, N).
Skip the reply format's report file: the integrator writes the batch report.

```
You are agent K of N on one large function, FUNC (batch NNN). Your file is build/team/FUNC/rK.c, a copy of the function's draft with comment markers: you own the lines between `/* REGION K */` and `/* END REGION K */`, plus `/* DECLS K */`...`/* END DECLS K */` in the declaration block for any locals you add. Edit nothing else in that file: the other regions belong to other agents and are merged back by marker. Never edit src/.
Goal: make your region's code match the ROM's in instruction count and control flow. `python3 tools/regions.py score FUNC build/team/FUNC/rK.c` prints, per region, our and the ROM's instruction counts (gap) and the differing instructions; get your region's gap to 0 and its differing count as low as you can. `python3 tools/match.py lines FUNC build/team/FUNC/rK.c` shows the differing instructions by source line; `python3 tools/match.py align FUNC build/team/FUNC/rK.c` shows only the instructions one side lacks, registers ignored; `python3 tools/match.py asm FUNC` is the original, and build/ghidra/c/FUNC.c the pseudocode (control flow, calls, constants, offsets; not source). Run `python3 tools/match.py brief FUNC` once for earlier attempts and recipes.
Do not chase register or stack-slot differences: they depend on the whole function and are handled after the merge. Do not run search.py.
When finished, reply with ONLY: REGION K: gap <ours-rom> differing <n> (before: gap <g0> differing <d0>); one line on what you changed; one line on what is left.
```

After the team: `python3 tools/regions.py splice FUNC build/team/FUNC/base.c 1=build/team/FUNC/r1.c 2=... -o build/team/FUNC/merged.c`,
then one agent (the "Large far misses" prompt with `--src build/team/FUNC/merged.c`)
does the whole-function pass and search; the integrator copies the result to
src/ when it scores lower than the draft.

## Reply format (every prompt ends with this)

```
When finished, first write build/reports/NNN.json (NNN = your batch number, three digits):
{"batch": NNN, "matched": ["func_..."], "unmatched": [{"func": "func_...", "score": N, "note": "what is left; what you tried"}], "asm": ["func_..."], "notes": ["reusable lesson", "..."]}
Then reply with ONLY:
MATCHED: <names>
UNMATCHED: <name - final score - one-line reason and what you tried>, ...
ASM: <names>
NOTES: <at most 3 lines of reusable lessons>
```
