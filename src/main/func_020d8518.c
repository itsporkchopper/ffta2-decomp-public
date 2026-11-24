#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dcb4[];
extern void func_020642a0(void *, void *, s32);
s32 func_020d8518(void *s)
{
    s32 a;
    void *p;
    func_01ff9218(s, data_0211dcb4, &a);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (p != 0) func_020642a0(Battle_GetContext() + 0x1b8 + 0x9c00, p, 0);
    return 2;
}
