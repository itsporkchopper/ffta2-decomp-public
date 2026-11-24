#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern u8 *func_020cb8c0(u32 v);

s32 func_ov007_021332e4(u32 a)
{
    u32 r;
    u8 *p;
    s32 v;
    if (a == 0) {
        return 0;
    }
    r = Unit_GetProperty(a, 9);
    p = func_020cb8c0(r >> 2);
    switch (r & 3) {
    case 0:
        v = p[0];
        break;
    case 1:
        v = p[1];
        break;
    case 2:
        v = p[2];
        break;
    default:
        v = p[3];
        break;
    }
    return v % 10 + 1;
}
