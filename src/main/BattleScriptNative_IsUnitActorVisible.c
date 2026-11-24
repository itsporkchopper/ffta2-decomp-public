#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
extern const char data_0211dc38[];
extern u32 UnitActor_IsVisible(void *);
s32 BattleScriptNative_IsUnitActorVisible(S *s)
{
    s32 a;
    void *p;
    u32 r;
    ScriptVm_ReadArguments(s, data_0211dc38, &a);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (p == 0) r = 0; else r = UnitActor_IsVisible(p);
    s->f208 = r;
    return 2;
}
