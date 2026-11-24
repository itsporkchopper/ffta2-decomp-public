#include "types.h"
extern const char data_0211dc00[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetWorldPosition(void *, s16, s16, s16);
s32 BattleScriptNative_SetUnitActorWorldPosition(void *self)
{
    s32 a, b, c, d;
    ScriptVm_ReadArguments(self, data_0211dc00, &a, &b, &c, &d);
    UnitActor_SetWorldPosition(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b, c, d);
    return 2;
}
