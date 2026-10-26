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

AGENTS.md, the guide's register/scheduling sections and brief's `xray:` /
`sched:` lines already route an agent to the tools; no skill is needed for
these. Tool gaps the runs exposed, fixed on main: `match.py brief FUNC SRC`
ignored SRC; search.py's decl mode could not reorder names inside one
`s32 i, j, k;` declaration.

## Next

- Harder register cases (func_020fe260: a split live range against a
  codegen temp; func_020faea8: param and local both need moving).
