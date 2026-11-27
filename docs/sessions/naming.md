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

The first twenty-five bulk landings covered 3670 verified aliases.
The twenty-sixth adds 17 functions, 96 initialized data objects, nine
intact BSS objects and 32 scoped bindings in Obj_CreateListWindow.
The tree has 8473/9968 global names and 11831 scoped bindings. Verdict
tables are under docs/research/names/. Use rebind.py for scoped maps.

The active wave has six refreshed functions in bulk_body_26/, 31 grouped
functions in bulk_call_graph_01/, 47 initialized objects in bulk_data_15/,
56 intact BSS candidates in bulk_bss_02/, and a scoped pass in
bulk_bindings_04/. Check full linked extents and declaration scopes.
OV000 has one held duplicate RNG function awaiting a specific name.
The five OV006/010/015 initialized data holds still need fuller evidence.
