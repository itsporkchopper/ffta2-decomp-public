#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dea4[];
extern void func_020990e4(u32, s32);
s32 func_020da47c(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dea4, &a, &b);
    func_020990e4(a & 0xff, b);
    return 2;
}
