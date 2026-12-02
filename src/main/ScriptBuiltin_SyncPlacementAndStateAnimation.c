#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinSyncPlacementAndStateAnimationArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 unit);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueStateAnimationByUnit(u8 *actorManager, s32 unit, s32 pauseAtFirstFrame);
s32 ScriptBuiltin_SyncPlacementAndStateAnimation(void *vm, u32 functionId)
{
    s32 unit;
    s32 t;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSyncPlacementAndStateAnimationArgumentFormat, &unit);
    UnitActor_SyncBattleSlotDirectionAndPlacement(unit);
    t = 1;
    goto c1;
b1:
    Battle_GetContext()->task->yield(t);
c1:
    if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) goto b1;
    UnitActor_QueueStateAnimationByUnit((u8 *)&Battle_GetContext()->actorManager, unit, 0);
    t = 1;
    goto c2;
b2:
    Battle_GetContext()->task->yield(t);
c2:
    if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) goto b2;
    return 2;
}
