#pragma opt_strength_reduction off
#include "types.h"

extern u8 *func_020cb888(s32 a);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern s32 func_020bc620(s32 a, s32 b);

s32 func_020b7f70(s32 a, s32 b)
{
    volatile u8 buf[4];
    volatile u8 *p;
    s32 i;
    s32 z;
    u8 v;
    s32 r;

    p = (volatile u8 *)func_020cb888(b);
    buf[0] = p[0];
    buf[1] = p[1];
    buf[2] = p[2];
    buf[3] = p[3];
    i = 0;
    z = 0;
    goto cond;
body:
    v = ((u8 *)buf)[i];
    r = (u8)UnitData_GetProperty(z, v, 0x7a);
    if (r != 0) {
        r = func_020bc620(r, a);
        if (r >= 0) {
            if (r != 0) {
                return v;
            }
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
