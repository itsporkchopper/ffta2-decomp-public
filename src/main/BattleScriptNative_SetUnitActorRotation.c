#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorRotationArgumentFormat[];
extern void UnitActor_SetRotation(void *, u16);
s32 BattleScriptNative_SetUnitActorRotation(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, gBattleScriptSetUnitActorRotationArgumentFormat, &a, &b);
    UnitActor_SetRotation(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b);
    return 2;
}
