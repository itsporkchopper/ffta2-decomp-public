#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dc24[];
extern void UnitActor_SetAlpha(void *, u32);
s32 BattleScriptNative_SetUnitActorAlpha(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dc24, &a, &b);
    UnitActor_SetAlpha(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), (u8)b);
    return 2;
}
