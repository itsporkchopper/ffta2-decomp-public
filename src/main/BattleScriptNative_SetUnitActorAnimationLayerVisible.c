#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptSetUnitActorAnimationLayerVisibleArgumentFormat[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetAnimationLayerVisible(void *, u32, s32, s32);
s32 BattleScriptNative_SetUnitActorAnimationLayerVisible(void *vmContext, u32 functionId)
{
    s32 unitKey, animationId, layerIndex, visibleRequest;
    void *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnitActorAnimationLayerVisibleArgumentFormat, &unitKey, &animationId, &layerIndex, &visibleRequest);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) UnitActor_SetAnimationLayerVisible(actor, (u16)animationId, layerIndex, visibleRequest);
    return 2;
}
