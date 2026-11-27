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
Refresh the shared build/asm_ref from the renamed config before selftest.
Run one tools/selftest.sh and check its exit before committing tools.
Commit tools and docs separately from src. Run one tools/land.sh gate
without pushing. Keep the verdict rows as the durable evidence.

The first twenty-eight landings covered 4032 verified aliases.
The twenty-ninth adds 100 functions, 11 initialized objects,
28 intact BSS objects and 28 scoped bindings. The tree has
8852/9968 global names and 11919 scoped bindings.
Verdict tables are under docs/research/names/. Use rebind.py for scoped maps.

The next wave has 82 dispatch targets in bulk_table_roles_01/, 46
functions with named users in bulk_body_31/, and eight data objects in
bulk_data_18/. Run names.py stale before reuse. OV000 has one held
duplicate RNG function. Five OV006/010/015 data holds need fuller evidence.
