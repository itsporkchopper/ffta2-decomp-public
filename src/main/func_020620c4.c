#include "types.h"
extern s32 func_020b4e18(s32 a, s32 b);
extern s32 func_020621f8(s32 a);
extern s32 Unit_TestFlag(s32 a, s32 b);
extern void func_02060b98(s32 a);
static inline BOOL z(s32 a)
{
    return func_020b4e18(a, 6) == 0;
}
s32 func_020620c4(s32 a)
{
    if (z(a)) return 0;
    if (func_020621f8(a) != 0) return 0;
    if (Unit_TestFlag(a, 9) != 0) return 0;
    if (Unit_TestFlag(a, 0) != 0) return 0;
    func_02060b98(a);
    return 1;
}
