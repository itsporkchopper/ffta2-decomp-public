#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
extern const char data_0211dc20[];
s32 BattleScriptNative_GetUnitActorAlpha(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dc20, &a);
    s->f208 = *((u8 *)UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) + 0x5a);
    return 2;
}
