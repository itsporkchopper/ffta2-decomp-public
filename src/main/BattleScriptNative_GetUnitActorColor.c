#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
extern const char data_0211dc2c[];
extern u32 UnitActor_GetColor(void *);
s32 BattleScriptNative_GetUnitActorColor(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dc2c, &a);
    s->f208 = UnitActor_GetColor(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a));
    return 2;
}
