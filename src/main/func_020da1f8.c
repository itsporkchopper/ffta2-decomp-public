#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de6c[];
extern void func_0206dd28(s32, s32);
s32 func_020da1f8(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211de6c, &a, &b);
    func_0206dd28(a, b);
    return 2;
}
