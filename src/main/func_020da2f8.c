#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de84[];
extern void func_020248f8(s32, s32);
s32 func_020da2f8(void *s)
{
    s32 a, b;
    s32 k;
    func_01ff9218(s, data_0211de84, &a, &b);
    switch (b) {
    case 1: k = 1; break;
    case 2: k = 2; break;
    default: k = 3; break;
    }
    func_020248f8(a, k);
    return 2;
}
