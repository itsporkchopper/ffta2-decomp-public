#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetUnitActorDepthOffsetArgumentFormat[];
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, s32);
s32 BattleScriptNative_SetUnitActorDepthOffset(void *vm, u32 functionId)
{
    s32 a, b;
    u8 *e;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorDepthOffsetArgumentFormat, &a, &b);
    e = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (e != 0) *(u16 *)(e + 0x5c) = b;
    return 2;
}
