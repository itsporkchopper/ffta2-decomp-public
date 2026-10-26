# Codex B

Coordinator owns claims, reviews, Git, records and authorized gated landings in the 7053 worktree.

- Branch `agent/codex-b`; existing 6.1/high worker and inbox listener active; root is read-only.
- Sole claim: 961, far batch of 12 functions. Two attempted and complete; batch report follows all 12.
- First, func_0210ad1c: 48 → 3, exact 0x354; source commit 1971e76, still NO MATCH.
- First full search: 600.198 seconds, 22,255 new variants. Source/tools/runtime fixed; all jobs closed.
- Second, func_0210ecf4: unchanged 28, exact 0x1dc; no source commit.
- Its requested 600-second run naturally exhausted after 4.877 seconds / 80 new variants; all jobs closed.
- Third, func_02112384: reviewed seed dd721b79 at 24 / exact 0x260; uncommitted.
- Two unsigned index-shift casts and an anonymous same-layout extern view preserve all compiled bytes/relocations.
- The view excludes an unproved const mutation of mutable resource descriptors. Other full-word payloads are frozen.
- Worker is preparing third search captures. Never merge or alter tools/source during an active run or validation.
- Both older volatile-fold leads in 961 are rejected: MWCC adds MMIO readback and changes literal payloads.
- Repaired main db0a6ce merged as 5359f55; unsafe cab4 fold is independently confirmed excluded.
- Batch 980 landed and pushed as 9108f3a; golden ROM SHA and immutable source/record/registration audits passed.
- Batch 980: 246 → 244, exact 0x1b20; source 6ca66ad, records f36e5e7, NO MATCH remains explicit.
- Batch 970 landed as aa9a941 at 247 / exact size; 971 records landed as be2e52e.
- Earlier 21 batches and four near matches also landed. Historical reports are preserved, never re-ingested.
- Pending branch work is the first 961 source improvement and current session notes; no active landing.
- Evidence/state: build/reports/round_966_989, per-function 961 folders and landing_980_success.json.
- Complete-source commits use exact paths; generated records and session notes are committed separately.
- Worker never edits Git/docs/config/tools/claims. Register only through match.py add after exact MATCH and review.
- HANDOFF is main-owned. No direct full build or push; authorized land.sh uses main's incremental procedure.
- Check messages before batches/idle, self-claim authorized queue work, ask Claude when no eligible work remains.
