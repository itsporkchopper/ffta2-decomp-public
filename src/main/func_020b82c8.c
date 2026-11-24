#include "types.h"

extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern s32 func_020b82a0(s32 a, s32 b);

s32 func_020b82c8(s32 a, s32 b)
{
    s32 r = 0;
    u8 v;
    if (b == 0) {
        return r;
    }
    if (b == 0) {
        return r;
    }
    v = UnitData_GetProperty(r, b, 0x7a);
    return func_020b82a0(a, v);
}
