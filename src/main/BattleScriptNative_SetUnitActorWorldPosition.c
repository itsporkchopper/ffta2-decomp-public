#include "types.h"
extern const char gBattleScriptNativeSetUnitActorWorldPositionArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetWorldPosition(void *, s16, s16, s16);
s32 BattleScriptNative_SetUnitActorWorldPosition(void *vm, u32 functionId)
{
    s32 unit, worldX, worldHeight, worldZ;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorWorldPositionArgumentFormat, &unit, &worldX, &worldHeight, &worldZ);
    UnitActor_SetWorldPosition(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit), worldX, worldHeight, worldZ);
    return 2;
}
