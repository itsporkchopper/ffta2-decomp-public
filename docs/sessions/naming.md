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

Only the integrator runs names.py lint and rename.py apply. Screen carryovers against the live registry before counting them.
Resolve cross-overlay warnings and duplicates before one combined apply.
Commit the five-column verify tables under docs/research/names/.
Run one tools/selftest.sh and check its exit before committing tools.
Commit tools and docs separately from src. Run one tools/land.sh gate
without pushing. Keep the verdict rows as the durable evidence.

The first sixteen bulk landings covered 2488 verified aliases. The
seventeenth adds 175 functions and 35 initialized data objects. The
tree has 7379/9968 global names and 11755 scoped bindings. The verdict
tables are under docs/research/names/.

The active wave has 111 functions in bulk_body_17/ including four
overlay functions, and 56 initialized main data candidates in
bulk_data_05/. Review full linked extents and check stale status.
The five OV006/010/015 initialized data holds still need fuller evidence.
