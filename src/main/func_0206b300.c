#include "types.h"
extern const char data_0211c654[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_0206d6bc(void);
extern void func_0206d6d8(void);
s32 func_0206b300(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211c654, &a);
    if (a != 0) func_0206d6bc(); else func_0206d6d8();
    return 2;
}
