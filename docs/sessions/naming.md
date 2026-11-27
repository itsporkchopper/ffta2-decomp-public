# Naming campaign

Goal active. Integrator worktree is agent/naming. Agents write proposal
and verification tables under build/research/names/naming-pass1/.

Aim for at least 100 accepted names per landing. Start with anonymous
one-statement functions and callbacks with named peers. Use
names.py pack --units and keep each inferred unit in one pack.
Rank the next functions with names.py next --by body --fresh.
Defer data whose users are anonymous and defer BSS splits until the
surrounding functions have names. Run names.py stale before reusing packs.

Run 4–6 read-only proposers when slots permit. The current session has
three worker slots. Assign one pack per agent with PROPOSE_PROMPT.txt.
Wait for the proposer to freeze each table, then run names.py high
and give those rows to a different verifier with VERIFY_PROMPT.txt. Measured signals point to
evidence. Confirm each name against source and original behavior.

Only the integrator runs names.py lint and rename.py apply. Resolve
cross-overlay warnings and duplicate names before one combined apply.
Commit the five-column verify tables under docs/research/names/.
Run one tools/selftest.sh and check its exit before committing tools.
Commit tools and docs separately from src. Run one tools/land.sh gate
without pushing. Keep the verdict rows as the durable evidence.

The first two bulk landings covered 126 and 128 aliases at fb853eb9
and cabb87ad. The third batch covers 103 functions from three large
and three small body-ranked packs. The tree has 5038/9968 global names
and 11755 scoped bindings. Verified aliases are recorded in the
bulk_cheap_01, bulk_body_01, and bulk_body_02 verdict tables.

The next body-ranked packs are under bulk_body_03/. Carry forward the
reviewed small packs from bulk_body_02 and check stale status before
reusing any pack directory.
