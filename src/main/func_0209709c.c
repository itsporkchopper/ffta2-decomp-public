#include "types.h"

extern s32 func_02094160(s32);
extern void func_0209703c(s32, s32, s32);
extern s32 func_020946c4(s32, s32);

s32 func_0209709c(s32 a, s32 x, s32 y, s32 c)
{
    s32 h = func_02094160(a);
    if (h == 0) {
        return 0;
    }
    func_0209703c(h, x, y);
    return func_020946c4(h, c);
}
