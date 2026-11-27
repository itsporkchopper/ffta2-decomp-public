#include "types.h"
typedef struct { u32 a; u32 b; } Ent;
extern void DC_FlushRange(void *, u32);
extern void GXS_LoadOAM(void *, s32, u32);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void DualScreen3D_InitSubOamGrid(Ent *p)
{
    s32 i, x, y, n;
    vu32 *r = (vu32 *)0x04001000;
    n = 0;
    *r = (*r & ~0x60) | 0x20;
    i = 0;
    goto c1;
b1: p[i].a = 0;
    p[i].b = 0;
    i++;
c1: if (i < 0x80) goto b1;
    y = 0;
    goto c2;
b2: x = 0;
    goto c3;
b3: p[n].a = ((u8)y | 0xc0000c00) | (((u32)x << 23) >> 7);
    *(u16 *)&p[n].b = (x / 8 + (y / 8) * 0x20) | 0xf000;
    x += 0x40;
    n++;
c3: if (x < 0x100) goto b3;
    y += 0x40;
c2: if (y < 0xc0) goto b2;
    DC_FlushRange(p, 0x400);
    GXS_LoadOAM(p, 0, 0x400);
}
