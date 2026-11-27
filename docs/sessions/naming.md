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

The first thirty-two landings covered 4545 verified aliases.
The thirty-third adds 52 functions, 12 initialized objects,
5 intact BSS objects and 70 scoped bindings. The tree has
9295/9968 global names and 12097 scoped bindings.
Verdict tables are under docs/research/names/. Use rebind.py for scoped maps.

The next wave reviews 18 earlier holds with newly named callers in
bulk_held_context_01/ and bulk_held_context_02/, plus four overlay functions
in bulk_overlay_02/, five main functions in bulk_body_46/, and two data objects
in bulk_data_25/.
OV000 has one held duplicate RNG function. Five OV006/010/015 data holds
need fuller evidence. Run names.py stale before reusing packs.
