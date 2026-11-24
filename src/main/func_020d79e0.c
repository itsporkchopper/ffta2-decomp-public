#include "types.h"
extern const char data_0211dc00[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern void func_0205da40(void *, s16, s16, s16);
s32 func_020d79e0(void *self)
{
    s32 a, b, c, d;
    ScriptVm_ReadArguments(self, data_0211dc00, &a, &b, &c, &d);
    func_0205da40(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b, c, d);
    return 2;
}
