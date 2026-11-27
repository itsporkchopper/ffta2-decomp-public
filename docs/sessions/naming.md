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

The first forty-eight landings covered 5054 verified aliases.
The forty-ninth adds 2 global names and 113 scoped bindings.
Two initialized-data boundaries isolate exact selector table prefixes.
The tree has 9737/10137 global names and 13535 scoped bindings.
Verdict tables are under docs/research/names/. Use rebind.py for scoped maps.

Next BSS candidates are in bulk_effect_storage_bounds_01/.
Initialized-data leads and fresh battle functions are in bulk_init_prefix_bounds_04/
and bulk_operational_frontier_02/. Scoped inventories are bulk_bindings_54/ through bulk_bindings_57/.
Run names.py stale before reusing packs.
