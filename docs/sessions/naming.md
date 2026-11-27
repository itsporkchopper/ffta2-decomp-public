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
Run names.py high on each complete proposal table and give those rows to
a different verifier with VERIFY_PROMPT.txt. Measured signals point to
evidence. Confirm each name against source and original behavior.

Only the integrator runs names.py lint and rename.py apply. Resolve
cross-overlay warnings and duplicate names before one combined apply.
Commit the five-column verify tables under docs/research/names/.
Run one tools/selftest.sh and check its exit before committing tools.
Commit tools and docs separately from src. Run one tools/land.sh gate
without pushing. Keep the verdict rows as the durable evidence.

The first bulk batch covers 116 functions from five 100-candidate packs
and ten reviewed OV008 globals. The other four OV008 data rows stay held.
The verified tables are bulk_cheap_01_{002,003,004,006,008}.tsv and
ov008_remaining_data_01.tsv. This brings the tree to 4807/9968 names
and leaves the existing 11755 scoped bindings unchanged.

The remaining cheap packs and the next body-ranked packs are queued
under bulk_cheap_01/ and bulk_body_01/. Finish the cheap pack reviews
and check stale status before applying the next combined batch.
