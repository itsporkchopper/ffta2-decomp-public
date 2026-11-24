#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dc74[];
extern void UnitActor_SetPivot(void *, s16, s16);
s32 BattleScriptNative_SetUnitActorPivot(void *s)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(s, data_0211dc74, &a, &b, &c);
    UnitActor_SetPivot(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b, c);
    return 2;
}
