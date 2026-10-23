#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de5c[];
extern void func_020ad82c(s32);
s32 func_020da0ac(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211de5c, &a);
    func_020ad82c(a);
    return 2;
}
