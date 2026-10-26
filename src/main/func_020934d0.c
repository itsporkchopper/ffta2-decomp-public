#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 h0; u8 b2; u8 b3; } E;
extern E *func_02092808(void *, s32, s32);
extern s32 func_020932d4(void *, s32, s32, u32);
s32 func_020934d0(void *s, s32 x, s32 y, u8 *oa, u8 *ob, s32 h)
{
    s32 cx;
    s32 cy;
    E *e;
    s32 sy = y;
    cx = x;
    cy = y;
    if (func_020932d4(s, x, y, 0xff) == 0) return 0;
    for (;;) {
        e = func_02092808(s, cx, cy);
        if (func_020932d4(s, cx, cy, h) != 0) {
            *oa = cx;
            *ob = cy;
            break;
        }
        if (e->h0 == 0) {
            *oa = x;
            *ob = sy;
            break;
        }
        cx = e->b2;
        cy = e->b3;
    }
    return 1;
}
