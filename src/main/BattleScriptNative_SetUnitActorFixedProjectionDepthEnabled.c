#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetUnitActorFixedProjectionDepthEnabledArgumentFormatStorage[];
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, s32);
extern s32 SpriteInstance_ForceProjectedDepthTo3968(u8 *);
s32 BattleScriptNative_SetUnitActorFixedProjectionDepthEnabled(void *vmContext, u32 functionId)
{
    s32 unitKey, enabled;
    UnitActor *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorFixedProjectionDepthEnabledArgumentFormatStorage, &unitKey, &enabled);
    actor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) {
        actor->positionCallback = enabled != 0 ? (void *)SpriteInstance_ForceProjectedDepthTo3968 : 0;
    }
    return 2;
}
