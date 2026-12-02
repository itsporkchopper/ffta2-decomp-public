# vmuse: remaining ScriptVm readers onto include/script_vm.h

Owner: agent vmuse, worktree ffta2-decomp-worktrees.noindex/vmuse, branch
agent/vmuse. Task: files that reach the ScriptVm context through raw
offsets or file-local prefix views use `ScriptVm *` and the named fields.
Candidates: build/claude-vmuse-candidates.txt (195, held by claude-3).

Phase 1: build/vmuse/real.txt (193: 164 field, 29 dead view),
build/vmuse/drop.txt (BattleVisual_RunActionScriptTask.c dropped;
AuctionBidderRuntime.c kept on claude's call). Baseline 228/228 MATCH.

Done (all 6 batches, build/vmuse/batches.txt): every real file and
AuctionBidderRuntime.c on ScriptVm; no 0x2NN VM offsets or prefix views
left (build/vmuse/vmviews.py: 0 files). unk_2d8 renamed restrictedMode.
battle_context.h BattleScriptRuntime.vm and auction_state.h scriptVm are
struct ScriptVm *; all 554 functions of the 404 includers MATCH.
Natives keep `void *vmContext` (table type ScriptVmNativeFunction) with
`ScriptVm *vmView = vmContext;`; dead-view builtins pass vmContext
straight to ScriptVm_ReadArguments. ScriptVm_* externs in touched files
match the definitions, except ReadArguments' fmt is `const char *`
(definition `char *fmt`).

State: finished; waiting for claude to land batches 4-6.

Tools (build/vmuse/, gitignored): checkfiles.sh FILE... (MATCH every
function of the files), convert.py/post*.py/fixorder.py (the rewrite),
citediff.sh (strict cite drift from uncommitted edits; uses git stash,
which is shared by all worktrees), includers.py, classify.py.
