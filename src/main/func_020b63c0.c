#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct {
    u16 h0;
    u8 pad2[0x10];
    u8 b12;
    u8 pad13[0x11];
    u8 a0 : 1;
    u8 a1 : 1;
    u8 a2 : 1;
    u8 a3 : 1;
    u8 a4 : 1;
    u8 a5 : 1;
    u8 a6 : 1;
    u8 a7 : 1;
    u8 c0 : 1;
    u8 c1 : 1;
    u8 c2 : 1;
    u8 c3 : 1;
    u8 c4 : 1;
} R;

extern R *ItemData_GetRecord(u32 h);

s32 func_020b63c0(u8 *o, u32 id)
{
    s32 i;
    R *r;
    u32 v;

    if (id == 0 || id == 0x80) {
        return 1;
    }
    i = 0;
    goto cond;
body:
    {
        u16 h = *(u16 *)(o + 0x44 + i * 2);
        if (h == 0) goto next;
        r = ItemData_GetRecord(h);
        if (id == 0x87) {
            if (r->b12 >= 0x45 && r->b12 <= 0x51) {
                return 2;
            }
        }
        if (r->h0 == id) {
            return 1;
        }
        if ((id & 0x80) == 0) goto next;
        v = 0;
        switch (id - 0x81) {
        case 0: v = r->a7; break;
        case 1: v = r->c0; break;
        case 2: v = r->c1; break;
        case 3: v = r->c2; break;
        case 4: v = r->c3 + r->a7; break;
        case 5: v = r->c4; break;
        }
        if (v != 0) {
            return 1;
        }
    }
next:
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
