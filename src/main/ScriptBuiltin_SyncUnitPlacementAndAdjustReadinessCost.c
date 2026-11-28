#include "types.h"
extern const char gScriptBuiltinSyncUnitPlacementAndAdjustReadinessCostArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 EventScript_GetSceneMode(void);
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_AdjustUnitOrderReadinessCost(u8 *p, s32 a);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 a);
extern void UnitActor_QueueStateAnimationByUnit(u8 *p, s32 a, s32 b);
extern void Battle_RefreshUnitOrderStripAndWait(u32 a);
s32 ScriptBuiltin_SyncUnitPlacementAndAdjustReadinessCost(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSyncUnitPlacementAndAdjustReadinessCostArgumentFormat, &a);
    if (EventScript_GetSceneMode() == 0)
        UnitActorManager_AdjustUnitOrderReadinessCost(Battle_GetContext() + 0x1b8 + 0x9c00, -30);
    UnitActor_SyncBattleSlotDirectionAndPlacement(a);
    UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, 0);
    Battle_RefreshUnitOrderStripAndWait(*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    return 2;
}
