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

The first thirty-nine landings covered 4928 verified aliases.
The fortieth adds 22 global names and 80 scoped bindings.
Twenty initialized-data boundaries retain the original section bytes. The tree has
9631/10074 global names and 12657 scoped bindings.
Verdict tables are under docs/research/names/. Use rebind.py for scoped maps.

The next wave covers 35 overlay candidates in bulk_overlay_data_04/,
bulk_overlay_data_05/ and bulk_overlay_data_06/. Seven more extents
are in bulk_overlay_initialized_audit_01/ and _02/.
OV000 has one held duplicate RNG function.
Run names.py stale before reusing packs.
