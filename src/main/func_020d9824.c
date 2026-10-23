#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dde4[];
extern void func_020989b0(s32, s32);
extern void func_02098bf8(s32, s32);
s32 func_020d9824(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dde4, &a, &b);
    if (b != 0) func_020989b0(a, b); else func_02098bf8(a, b);
    return 2;
}
