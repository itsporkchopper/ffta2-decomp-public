#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeSetUnitActorVisibleArgumentFormat[];
extern void UnitActor_SetVisible(void *, s32);
s32 BattleScriptNative_SetUnitActorVisible(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorVisibleArgumentFormat, &a, &b);
    UnitActor_SetVisible(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b);
    return 2;
}
