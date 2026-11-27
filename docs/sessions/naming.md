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

The first sixty-one landings covered 5109 verified aliases.
The sixty-second adds 16 global names and 102 scoped bindings.
Named sound-capture fields have exact spans. The AI opcode names reflect confirmed mode behavior.
The tree has 9806/10200 global names and 14995 scoped bindings.
Verdict tables are under docs/research/names/. Use rebind.py for scoped maps.

Environment commands and text pages are in bulk_bindings_102/ and bulk_bindings_103/.
The effect-load request storage audit is in bulk_efx_request_layout_audit_01/.
The shared AI storage has 68 named users. See bulk_ai_runtime_storage_audit_01/.
Run names.py stale before reusing packs.
