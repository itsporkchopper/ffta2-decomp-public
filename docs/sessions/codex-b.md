# Codex B

Coordinator owns claims, reviews, Git, records and authorized gated landings in the 7053 worktree.

- Branch `agent/codex-b`; existing 6.1/high worker and inbox listener active; root is read-only.
- Sole claim: 961, far batch of 12 functions. Three attempted and complete; batch report follows all 12.
- First, func_0210ad1c: 48 → 3, exact 0x354; source commit 1971e76, still NO MATCH.
- First full search: 600.198 seconds, 22,255 new variants. Source/tools/runtime fixed; all jobs closed.
- Second, func_0210ecf4: unchanged 28, exact 0x1dc; no source commit.
- Its requested 600-second run naturally exhausted after 4.877 seconds / 80 new variants; all jobs closed.
- Third, func_02112384: 24 → 22 / exact 0x260, source commit 6421ba7, still NO MATCH.
- Two unsigned index-shift casts and an anonymous same-layout extern view preserve all compiled bytes/relocations.
- The view excludes an unproved const mutation of mutable resource descriptors. Other full-word payloads are frozen.
- Third full run closed naturally: 600.666 seconds / 24,271 new; selected exact 68f67f68 after closure.
- Fourth, func_02112d28, intake at incoming 39 / exact 0x584. No own search or landing active at this transition.
- Both older volatile-fold leads in 961 are rejected: MWCC adds MMIO readback and changes literal payloads.
- Repaired main db0a6ce merged as 5359f55; unsafe cab4 fold is independently confirmed excluded.
- Batch 980 landed and pushed as 9108f3a; golden ROM SHA and immutable source/record/registration audits passed.
- Batch 980: 246 → 244, exact 0x1b20; source 6ca66ad, records f36e5e7, NO MATCH remains explicit.
- Batch 970 landed as aa9a941 at 247 / exact size; 971 records landed as be2e52e.
- Earlier 21 batches and four near matches also landed. Historical reports are preserved, never re-ingested.
- Pending branch sources: first draft 1971e76 and third draft 6421ba7. Canonical 961 records follow all 12 results.
- Evidence/state: build/reports/round_966_989, per-function 961 folders and landing_980_success.json.
- Complete-source commits use exact paths; generated records and session notes are committed separately.
- Worker never edits Git/docs/config/tools/claims. Register only through match.py add after exact MATCH and review.
- HANDOFF is main-owned. No direct full build or push; authorized land.sh uses main's incremental procedure.
- Check messages before batches/idle, self-claim authorized queue work, ask Claude when no eligible work remains.
