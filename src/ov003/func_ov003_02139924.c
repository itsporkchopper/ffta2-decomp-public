#include "types.h"

typedef struct { u8 p0[4]; s32 x; s32 y; } O;
typedef struct { u8 pad[0x1bc]; O *o; u8 pad2[0x8360 - 0x1c0]; u8 *e; s32 n; } G;
extern G *data_ov003_0213f0a0;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_ov003_02139924(s32 sel)
{
    s32 i;
    s32 n;
    u8 *e;
    O *o;
    e = data_ov003_0213f0a0->e;
    o = data_ov003_0213f0a0->o;
    n = data_ov003_0213f0a0->n;
    i = 0;
    goto test;
body:
    *(s32 *)(e + 4 + i * 0x30) = *(s32 *)(e + i * 0x30 + 0xc);
    if (sel != i) {
        *(s32 *)(e + i * 0x30 + 8) = *(s32 *)(e + i * 0x30 + 0x10);
    } else {
        *(s32 *)(e + 8 + i * 0x30) = *(s32 *)(e + i * 0x30 + 0x10);
        o->x = *(s32 *)(e + 4 + i * 0x30) << 12;
        o->y = *(s32 *)(e + 8 + i * 0x30) << 12;
    }
    i++;
test:
    if (i < n) goto body;
}
