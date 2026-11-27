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

The first twenty-one bulk landings covered 3198 verified aliases.
The twenty-second adds 68 functions and 64 initialized data objects.
The tree has 8011/9968 global names and 11755 scoped bindings. Verdict
tables are under docs/research/names/.

The active wave has 67 refreshed functions in bulk_body_22/, 11 grouped
functions in bulk_units_02/, and 64 initialized objects in bulk_data_10/.
Inspect actual dependencies, full linked extents and relocation roles.
OV000 has one held duplicate RNG function awaiting a specific name.
The five OV006/010/015 initialized data holds still need fuller evidence.
