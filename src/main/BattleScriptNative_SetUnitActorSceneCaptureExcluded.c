#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativeSetUnitActorSceneCaptureExcludedArgumentFormatStorage[];
extern UnitActor *UnitActor_FindByUnit(void *, s32);
s32 BattleScriptNative_SetUnitActorSceneCaptureExcluded(void *vmContext, u32 functionId)
{
    s32 unitKey, excluded;
    UnitActor *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorSceneCaptureExcludedArgumentFormatStorage, &unitKey, &excluded);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) {
        if (excluded != 0) actor->flags |= 0x40; else actor->flags &= ~0x40;
    }
    return 2;
}
