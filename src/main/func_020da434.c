#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de9c[];
extern s32 func_02045908(u8 *);
s32 func_020da434(u8 *s)
{
    s32 a, b;
    u8 v[2];
    func_01ff9218(s, data_0211de9c, &a, &b);
    v[0] = a;
    v[1] = b;
    *(s32 *)(s + 0x208) = func_02045908(v);
    return 2;
}
