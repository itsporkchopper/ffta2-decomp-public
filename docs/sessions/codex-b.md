# Codex B

Resumed explicitly by the user; coordinator owns claims, review, Git, records and gated landings.

- Branch `agent/codex-b`; own worktree `/Users/jocole/.codex/worktrees/7053/ffta2-decomp`.
- Sole active claim: 970, `func_02031dbc`, ROM size 0xdfc; fresh baseline 249, size +16 bytes.
- Current main a25c8a6 merged; current source frozen in `build/reports/round_966_989/970/initial.c`.
- Existing 6.1/high source worker audits full ASM/control/codegen; coordinator independently reviews exact candidates and contracts.
- Read latest xray/trial/search rules: default parameter narrowing and xray are active; unsafe parameters must be frozen.
- No active own search or landing yet; no duplicate claim for released 974.
- Batch 971 completed 1801.946 seconds / 21518 new variants, unchanged score 91; records a848d05 already landed by Claude in be2e52e (ancestry verified).
- Earlier 21 batches and four near matches landed with the original ROM SHA-1; old round evidence remains archived.
- New evidence/state: `build/reports/round_966_989/`; canonical reports in `build/reports/NNN.json`.
- Worker never edits Git/docs/config/tools or claims; coordinator uses ingest/prune and official registration tools.
- Preserve incoming main changes and historical report provenance; do not re-ingest superseded old rows.
- HANDOFF stays main-owned. No direct full build or push; authorized `sh tools/land.sh --push agent/codex-b` hands off to main's procedure.
- Read messages before each batch/idle; claim work autonomously and keep Claude informed. Request work if the eligible queue is empty.
