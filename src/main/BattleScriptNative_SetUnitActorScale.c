#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorScaleArgumentFormat[];
extern void UnitActor_SetScale(void *, s32, s32);
s32 BattleScriptNative_SetUnitActorScale(void *vm, u32 functionId)
{
    s32 unitKey;
    float scaleX, scaleY;
    void *actor;
    float roundedScaleY, roundedScaleX;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnitActorScaleArgumentFormat, &unitKey, &scaleX, &scaleY);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    if (scaleY > 0) roundedScaleY = 0.5f + 4096.0f * scaleY; else roundedScaleY = 4096.0f * scaleY - 0.5f;
    if (scaleX > 0) roundedScaleX = 0.5f + 4096.0f * scaleX; else roundedScaleX = 4096.0f * scaleX - 0.5f;
    UnitActor_SetScale(actor, (s32)roundedScaleX, (s32)roundedScaleY);
    return 2;
}
