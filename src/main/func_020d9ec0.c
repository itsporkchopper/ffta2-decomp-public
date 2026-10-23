#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de2c[];
extern void func_02042460(s32, s32);
s32 func_020d9ec0(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211de2c, &a, &b);
    func_02042460(a, b);
    return 2;
}
