#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetUnitActorDepthOffsetArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, s32);
s32 BattleScriptNative_SetUnitActorDepthOffset(void *vmContext, u32 functionId)
{
    s32 unitKey, depthOffset;
    UnitActor *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorDepthOffsetArgumentFormat, &unitKey, &depthOffset);
    actor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) actor->depthOffset = depthOffset;
    return 2;
}
