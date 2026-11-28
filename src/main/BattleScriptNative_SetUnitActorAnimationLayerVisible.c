#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptSetUnitActorAnimationLayerVisibleArgumentFormat[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetAnimationLayerVisible(void *, u32, s32, s32);
s32 BattleScriptNative_SetUnitActorAnimationLayerVisible(void *vm, u32 functionId)
{
    s32 unitKey, animationId, layerIndex, visibleRequest;
    void *actor;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnitActorAnimationLayerVisibleArgumentFormat, &unitKey, &animationId, &layerIndex, &visibleRequest);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    if (actor != 0) UnitActor_SetAnimationLayerVisible(actor, (u16)animationId, layerIndex, visibleRequest);
    return 2;
}
