#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dc4c[];
extern s32 func_02059280(void);
extern s32 func_02064d9c(void *);
s32 func_020d7efc(void *s)
{
    s32 a;
    s32 *b, *c;
    void *p;
    func_01ff9218(s, data_0211dc4c, &a, &b, &c);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    *b = func_02059280();
    *c = func_02064d9c(p);
    return 2;
}
