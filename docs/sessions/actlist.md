# actlist: battle action results and AI action candidates

Owner: agent actlist, worktree ffta2-decomp-worktrees.noindex/actlist,
branch agent/actlist. Task: shared types for the records behind
Battle_GetPrimaryActionUnitList() and Battle_GetCurrentAiActionList(), and
the remaining local views of Battle_GetContext(); scope is the 18 files in
build/claude-actlist-candidates.txt (main checkout) plus headers.

Header: include/battle_action.h (not battle_context.h: these are separate
heap blocks or blocks of the unit AI runtime, not context regions).
BattleActionList 0x20, BattleActionDescriptor 0x1c, BattleActionResult
0x48, BattleUnitResult 0x17c with BattleUnitResultStep[5] (0x38) and
BattleUnitResultValue[4]; AiActionCandidate 0x48, AiActionList 0x6c08
(8 + 0x180 * 0x48). Sizes from the allocations/fills cited in the header.

State: done. Batch A (b752a207d, docs 8313a4910): 8 primary-list files
and 4 AI files typed. Batch B (c2984842c, docs 1a1ef3ee5): context views in
BattleUnitAiRuntime.c (-> BattleContext), Battle_QueueAiAbilityAction.c and
Battle_RunUnitMovementSelection.c (-> BattleActionCommand, AiActionCandidate),
ScriptBuiltin_ReplaceWorkingEntrySlot.c (-> Unit). 47/47 functions MATCH.
viewcensus: PrimaryActionUnitList 8/10 -> 0, CurrentAiActionList 4/4 -> 0,
Battle_GetContext 6/9 -> 2/5.

Left on purpose (claude, 2026-11-29: separate targets, not this task):
- Battle_SetUnusedMapGraphicsRangeBounds.c:10-14: RangePoolBoundsView over
  spriteAnimManager.texturePool/palettePool (needs a RangePool type).
- BattleContextRuntime.c:280: BattleScriptVmView over battleScriptVm (needs
  a ScriptVm type; ~31 files hold ScriptVm views).
- Non-action views in the touched files stay (script VM/visual state in
  DispatchActionVisualNative, the AI runtime state in QueueAiAbilityAction
  and BattleUnitAiRuntime, the wait context in RunUnitMovementSelection).

Tools (build/actlist/, gitignored): checkfiles.sh (MATCH all functions of
files), showcites.py (print every cited line of a header), trial/.
