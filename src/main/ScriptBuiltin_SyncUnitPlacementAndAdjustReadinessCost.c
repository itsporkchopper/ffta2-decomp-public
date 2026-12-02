#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinSyncUnitPlacementAndAdjustReadinessCostArgumentFormat[];
extern s32 EventScript_GetSceneMode(void);
extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_AdjustUnitOrderReadinessCost(u8 *actorManager, s32 readinessCostDelta);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 unit);
extern void UnitActor_QueueStateAnimationByUnit(u8 *actorManager, s32 unit, s32 pauseAtFirstFrame);
extern void Battle_RefreshUnitOrderStripAndWait(u32 taskContext);
s32 ScriptBuiltin_SyncUnitPlacementAndAdjustReadinessCost(void *self, u32 functionId)
{
    s32 unit;
    ScriptVm_ReadArguments(self, gScriptBuiltinSyncUnitPlacementAndAdjustReadinessCostArgumentFormat, &unit);
    if (EventScript_GetSceneMode() == 0)
        UnitActorManager_AdjustUnitOrderReadinessCost((u8 *)&Battle_GetContext()->actorManager, -30);
    UnitActor_SyncBattleSlotDirectionAndPlacement(unit);
    UnitActor_QueueStateAnimationByUnit((u8 *)&Battle_GetContext()->actorManager, unit, 0);
    Battle_RefreshUnitOrderStripAndWait((u32)Battle_GetContext()->task);
    return 2;
}
