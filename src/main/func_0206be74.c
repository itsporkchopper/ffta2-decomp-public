#include "types.h"
extern const char data_0211c680[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_0206bcec(s32, s32);
s32 func_0206be74(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211c680, &a);
    func_0206bcec(a, 0);
    return 2;
}
