#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char data_0211dd58[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void func_0205e754(void *, u32, s32, s32);
s32 func_020d9110(void *s)
{
    s32 a, b, c, d;
    void *o;
    ScriptVm_ReadArguments(s, data_0211dd58, &a, &b, &c, &d);
    o = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (o != 0) func_0205e754(o, (u16)b, c, d);
    return 2;
}
