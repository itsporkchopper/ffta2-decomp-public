#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorRotationArgumentFormat[];
extern void UnitActor_SetRotation(void *, u16);
s32 BattleScriptNative_SetUnitActorRotation(void *vm, u32 functionId)
{
    s32 unitKey, rotationValue;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnitActorRotationArgumentFormat, &unitKey, &rotationValue);
    UnitActor_SetRotation(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey), rotationValue);
    return 2;
}
