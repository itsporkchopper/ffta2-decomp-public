#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211debc[];
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, s32);
s32 func_020da570(void *s)
{
    s32 a, b;
    u8 *e;
    func_01ff9218(s, data_0211debc, &a, &b);
    e = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (e != 0) *(u16 *)(e + 0x5c) = b;
    return 2;
}
