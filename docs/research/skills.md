# Skills R&D

Skills (`.claude/skills/`, linked from `.agents/skills/`) are tested the
superpowers:writing-skills way: run fresh agents on a task WITHOUT the
skill first, and write a skill only for what they get wrong. Started
2026-10-26 (rnd).

## Baselines without a skill (Opus, scratch drafts, no src/ edits)

| scenario | draft | result | path |
|---|---|---|---|
| A: register swap, declaration order | func_ov003_02137538 pre-fix, 13 | 0 in 6 calls | diff -> regs -> guide -> `xray.py` "declare j before i" |
| B: one moved instruction | func_020459b0 pre-fix, 2 | 0 in 4 calls | brief (board post gave the fix) and `xray.py sched` agreed |
| C: split range vs constant temp | func_020fe260, 6 | 0 in ~23 calls | xray: the 5 is a codegen temp numbered above every local; held it in `u8 n` under `opt_propagation off`, moved the loop onto an unused local |
| E: extend the xray hook (list spill code after insertspillcode) | tools task | done in 17 calls | kept host calls out of the hook, checked objects identical, selftest; landed as `xray.py passes` spill listing |
| D: param must be colored first | func_020faea8, 9 | 0 in ~21 calls | xray: o had degree 12 like everything else; dropped `opt_lifetimes off` and param reuse so o's degree passed K, then ordered declarations |
| F: write a mutation, trial it, hand gains on | swap (adjacent statements) | done in 33 calls | 2 safe gains; caught a stale worktree draft (already matched on main) and two search.py hazards |

AGENTS.md, the guide's register/scheduling sections and brief's `xray:` /
`sched:` lines already route an agent to the tools; no skill is needed for
A and B. Tool gaps the runs exposed, fixed on main: `match.py brief FUNC SRC`
ignored SRC; search.py's decl mode could not reorder names inside one
`s32 i, j, k;` declaration.

C and D were on the guide's "Still open" list; both matched without a
skill (handed to the integrator). What the agents said they lacked is
tool output and guide recipes, not process:

- xray had no hint for a constant temp ("hold the constant in a variable
  under `opt_propagation off`") or for reaching degree K ("a vreg whose
  degree reaches K is colored first; reusing params under lifetimes off
  keeps every degree equal").
- The order of `@N` numbers across different variables is unknown (C had
  to try variables).
- `brief` ignored a SRC path (fixed); search's decl mode missed swaps
  inside one declaration (fixed).

F (a tools-and-handoff cycle) also needed no skill. It found what the
process lacked, both now in tools: a variant must be checked against
main's draft and the batch claims before it is handed on (trial.py's
docstring); order-mode moves could push a statement into a braceless
`if` body, split a multi-line statement, and reorder reads of
address-taken locals (fixed in search.py's line model).

Conclusion: none of the five baselines (four matching tasks, one tools
task) showed a failure a skill would fix; each finished, and the gaps
they reported were tool output and guide recipes, now added. No skill was
written. Candidates to test next: the integrator's procedure under
today's changes (rnd hands improvements to the integrator, per-hash xray
builds), and a Codex session's start-up (it has only the Ghidra skill).
