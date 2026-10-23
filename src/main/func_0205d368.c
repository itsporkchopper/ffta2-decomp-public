#include "types.h"
extern u32 func_020b5424(void *a, s32 b);
extern s32 func_02065d94(void *a);
extern s32 func_02065fb4(void *a);
extern s32 func_02065ea8(void *a);
extern const s8 data_02119c8a[];
extern const s8 data_02119c7a[];
extern const s8 data_02119c94[];

#pragma opt_strength_reduction off
s32 func_0205d368(u8 *out, void *o, u32 x, u32 y)
{
    u32 i;
    const s8 *t;
    u8 *q;
    if (x == 0xff) x = (u8)func_020b5424(o, 0x2e);
    if (y == 0xff) y = (u8)func_020b5424(o, 0x2f);
    if (func_02065d94(o) != 0) {
        if (out != 0) {
            out[0] = x;
            out[1] = y;
            q = out + 2;
            t = data_02119c8a;
            for (i = 0; i < 5; i++) {
                q[0] = x + t[0];
                q[1] = y + t[1];
                t += 2;
                q += 2;
            }
        }
        return 6;
    }
    if (func_02065fb4(o) != 0) {
        if (out != 0) {
            out[0] = x;
            out[1] = y;
            q = out + 2;
            t = data_02119c7a;
            for (i = 0; i < 8; i++) {
                q[0] = x + t[0];
                q[1] = y + t[1];
                t += 2;
                q += 2;
            }
        }
        return 9;
    }
    if (func_02065ea8(o) != 0) {
        if (out != 0) {
            out[0] = x;
            out[1] = y;
            q = out + 2;
            t = data_02119c94;
            for (i = 0; i < 2; i++) {
                q[0] = x + t[0];
                q[1] = y + t[1];
                t += 2;
                q += 2;
            }
        }
        return 3;
    }
    if (out != 0) {
        out[0] = x;
        out[1] = y;
    }
    return 1;
}
#pragma opt_strength_reduction reset
