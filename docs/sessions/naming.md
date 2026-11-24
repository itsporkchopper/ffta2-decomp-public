# Naming campaign

Resumed by user. Goal: meaningful names for all functions/globals/params,
locals and understood fields. No push authorized or performed.
Branch agent/naming; main b33e0beb contains four successful naming landings.
Original-ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landed:540 function/global names +209 scoped bindings.
Gates:205ff056,2bae10fb,2d9a92af,b33e0beb; original SHA-1 and100%code pass.
Shared asm_ref cleared after every completed naming landing.

Landing5 committed, next gate:
-180 symbols: VM60,SDK02 60,resource02 60 (including2pointer arrays).
-361 scoped bindings: VM180 +SDK181;47 changed/50 examined files.
-All50 functions MATCH; both Python3.9 selftests PASS.
-Independent review5 PASS; exact AST/scope/record/data provenance verified.
-Commits f66e52b2 tools,bd8553b4 src/config; full ROM gate NOT run yet.
-Current tree:720 symbol renames +570 scoped;1027 non-placeholder symbols.
-Remaining anonymous:6786 funcs,1424 data,704 BSS,4 labels.
-Persistent verified TSV:778 decisions,720 accepted; original458 proposals
  reviewed,58 unsupported decisions retain concrete follow-up leads.

Queued (NOT APPLIED):render_extra_01_out.tsv60 functions.
Active investigators:
-name_render_01: render_locals_01 for up to25 functions (patch beforeglobals).
-name_game_c1: vm_extra_02 up to60 more VM/event/battlecalc symbols.
-SDK extra03 task queued after concurrency slot frees; earlier call did notrun.

Artifacts: build/research/names/naming-pass1/ (all inputs,outputs,evidence,
patches,hashes,reviews). landing5_base_commit.txt=b33e0beb.
Tracked evidence: docs/research/names/verified-2026-11-23.tsv and companions.
Next: gate landing5 without push; verify/apply render scoped patch before
render globals, combine future VM/SDK names and continue investigation.
Source must stay identifier-only; types/layout/order/controlflow unchanged.
Do not declare full goal complete after a batch. Other sessions stay paused.
