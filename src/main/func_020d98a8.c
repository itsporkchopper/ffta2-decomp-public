#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211ddf0[];
extern void func_020a06e4(u32, u32);
s32 func_020d98a8(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211ddf0, &a, &b);
    func_020a06e4(a & 0xff, b & 0xff);
    return 2;
}
