#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptNativeSetUnitActorHideMarkArgumentFormatStorage[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetHideMark(void *, s32);
s32 BattleScriptNative_SetUnitActorHideMark(void *vm, u32 functionId)
{
    s32 a, b;
    void *o;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorHideMarkArgumentFormatStorage, &a, &b);
    o = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (o != 0) UnitActor_SetHideMark(o, b);
    return 2;
}
