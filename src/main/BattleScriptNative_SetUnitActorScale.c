#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorScaleArgumentFormat[];
extern void UnitActor_SetScale(void *, s32, s32);
s32 BattleScriptNative_SetUnitActorScale(void *vmContext, u32 functionId)
{
    s32 unitKey;
    float scaleX, scaleY;
    void *actor;
    float roundedScaleY, roundedScaleX;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnitActorScaleArgumentFormat, &unitKey, &scaleX, &scaleY);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    if (scaleY > 0) roundedScaleY = 0.5f + 4096.0f * scaleY; else roundedScaleY = 4096.0f * scaleY - 0.5f;
    if (scaleX > 0) roundedScaleX = 0.5f + 4096.0f * scaleX; else roundedScaleX = 4096.0f * scaleX - 0.5f;
    UnitActor_SetScale(actor, (s32)roundedScaleX, (s32)roundedScaleY);
    return 2;
}
