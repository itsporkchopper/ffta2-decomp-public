#include "types.h"

typedef struct {
    u16 a;
    u16 cnt : 10;
    u16 mid : 5;
    u16 flag : 1;
} Ent;

typedef struct N {
    u8 pad0[0xa];
    s16 fa;
    s16 fc;
    u8 padE[2];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    u8 f20_0 : 1;
    u8 pad21[3];
    Ent e[4];
    u8 pad34[0x124 - 0x34];
    u16 f124;
    u8 f126;
} N;

extern u32 func_02084590(void);

#pragma opt_strength_reduction off
void func_0204b48c(N *o)
{
    s32 i;
    Ent *e;
    s32 z;
    if (o->f20_0 == 0) return;
    if (o->f1c != 0) return;
    i = 0;
    *(vu32 *)0x40004a8 = 0x2b900000 | ((u32)o->f14 >> 3);
    *(vu32 *)0x40004a4 = 0x1f0000c0 | (o->f126 << 16);
    *(vu32 *)0x4000440 = 1;
    z = i;
    *(vu32 *)0x4000444 = z;
    *(vu32 *)0x4000470 = o->fa;
    *(vu32 *)0x4000470 = o->fc;
    *(vu32 *)0x4000470 = o->f10;
    *(vu32 *)0x4000480 = o->f124;
    *(vu32 *)0x4000500 = 1;
    goto cond;
body:
    e = &o->e[i];
    if (e->cnt == 0) {
        u32 r;
        s32 idx;
        s16 x0;
        s16 x1;
        u32 v0;
        u32 v1;
        idx = i;
        r = func_02084590();
        *(vu32 *)0x40004ac = (r + (e->mid << 3)) >> 3;
        x0 = (s16)(idx << 8);
        x1 = (s16)((idx + 1) << 8);
        v0 = (u16)x0 << 16;
        v1 = (u16)x1 << 16;
        *(vu32 *)0x4000444 = z;
        *(vu32 *)0x4000470 = *(u8 *)e;
        *(vu32 *)0x4000470 = z;
        *(vu32 *)0x4000470 = z;
        *(vu32 *)0x4000488 = v0;
        *(vu32 *)0x400048c = z;
        *(vu32 *)0x400048c = z;
        *(vu32 *)0x4000488 = v1;
        *(vu32 *)0x400048c = 0x100000;
        *(vu32 *)0x400048c = z;
        *(vu32 *)0x400048c = 0x100010;
        *(vu32 *)0x4000488 = v1 | 0x100;
        *(vu32 *)0x400048c = z;
        *(vu32 *)0x4000488 = v0 | 0x100;
        *(vu32 *)0x400048c = 0x10;
        *(vu32 *)0x400048c = z;
        *(vu32 *)0x4000448 = 1;
    }
    i++;
cond:
    if (o->e[i].flag == 1) goto body;
    *(vu32 *)0x4000504 = 0;
    *(vu32 *)0x4000448 = 1;
}
