#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de34[];
extern void func_02042534(s32, s32, s32);
s32 func_020d9ef4(void *s)
{
    s32 a, b, c;
    func_01ff9218(s, data_0211de34, &a, &b, &c);
    func_02042534(a, b, c);
    return 2;
}
