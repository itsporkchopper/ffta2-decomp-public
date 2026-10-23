#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern const char data_0211dddc[];
extern void *func_0205d828(void *, s32);
extern void func_0205967c(void *, s32);
s32 func_020d97c0(void *s)
{
    s32 a, b;
    void *o;
    func_01ff9218(s, data_0211dddc, &a, &b);
    o = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (o != 0) func_0205967c(o, b);
    return 2;
}
