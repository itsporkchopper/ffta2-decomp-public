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

The first seventy-eight landings covered 5183 verified aliases.
The seventy-ninth adds 3 global names and 116 scoped bindings.
The three main BSS names cover a status-icon flag, a post-sleep callback record and the unit table. Their trailing storage stays anonymous.
The tree has 9867/10234 global names and 17251 scoped bindings.
Verdict tables are under docs/research/names/. Use rebind.py for scoped maps.

Overlay widget scopes are in bulk_bindings_149/ through bulk_bindings_151/.
The next data and function packs are bulk_data_ready_81/001 and bulk_reopen_82/004.
Run names.py stale before reusing packs.
