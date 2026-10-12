#include "types.h"

typedef struct { u8 p0[4]; s32 x; s32 y; } O;
typedef struct { u8 pad[0x1bc]; O *o; u8 pad2[0x8360 - 0x1c0]; u8 *e; s32 n; } G;
extern G *data_ov003_0213f0a0;

#pragma opt_strength_reduction off
void func_ov003_02139924(s32 sel)
{
    G *g = data_ov003_0213f0a0;
    s32 i = 0;
    u8 *e = g->e;
    O *o = g->o;
    s32 n = g->n;
    goto test;
body:
    {
        s32 off = i * 0x30;
        u8 *p = e + off;
        u8 *p4 = e + 4;
        u8 *p8 = e + 8;
        s32 v;
        *(s32 *)(p4 + off) = *(s32 *)(p + 0xc);
        v = *(s32 *)(p + 0x10);
        if (sel != i) {
            *(s32 *)(p + 8) = v;
        } else {
            *(s32 *)(p8 + off) = v;
            o->x = *(s32 *)(p4 + off) << 12;
            o->y = *(s32 *)(p8 + off) << 12;
        }
    }
    i++;
test:
    if (i < n) goto body;
}
#pragma opt_strength_reduction reset
