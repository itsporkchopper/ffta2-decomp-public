#include "types.h"
extern s32 func_020b4e18(s32 a, s32 b);
extern s32 func_020b5980(s32 a, s32 b);
extern s32 func_020621f8(s32 a);
extern s32 Unit_TestFlag(s32 a, s32 b);
static inline BOOL z(s32 a)
{
    return func_020b4e18(a, 6) == 0;
}
s32 func_02062140(s32 a)
{
    if (z(a)) return 0;
    if (func_020621f8(a) != 0) return 0;
    if (func_020b5980(a, 2) != 0) return 0;
    if (Unit_TestFlag(a, 9) != 0) return 0;
    if (Unit_TestFlag(a, 0x18) != 0) return 0;
    if (Unit_TestFlag(a, 0) != 0) return 0;
    switch (Unit_TestFlag(a, 0x1b)) {
    default: return 0;
    case 0: return 1;
    }
}
