#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
extern u32 *func_02053b38(void);
extern void func_0204cdb4(s32 h, s32 c);
extern void func_0204ccb4(s32 h, s32 c);
extern s32 func_0204cd80(s32 h);
extern s32 func_0204cb50(s32 h);

#define R(a) (*(vu32 *)(a))
static inline u32 PK(u32 hi, u32 lo){ s32 h = (s32)(hi << 8) >> 16; s32 l = (s32)(lo << 8) >> 16; return (u32)(u16)l | ((u32)(u16)h << 16); }

typedef struct { u32 b : 1; } F;
typedef struct {
    u8 n; u8 pad1; u8 sel; u8 pad3; u8 pad4[4];
    s16 h[4];
    u32 fl[1];
} L;

void func_0204ebe0(u8 *o, s32 a)
{
    s32 na;
    u32 t4;
    vu32 *pa;
    s32 hh;
    s32 x;
    u8 i;
    u32 *g;
    u32 t0, t1, t2, t3;
    g = func_02053b38();
    i = 0;
    goto c1;
b1:
    {
        if (((F *)(o + 0x10))[i].b == 1) {
            func_0204cdb4(((s16 *)(o + 8))[i], 0x4210);
            func_0204ccb4(((s16 *)(o + 8))[i], 0);
        } else {
            func_0204cdb4(((s16 *)(o + 8))[i], 0x7fff);
            if (i == o[2]) func_0204ccb4(((s16 *)(o + 8))[i], 9);
            else func_0204ccb4(((s16 *)(o + 8))[i], 0);
        }
    }
    i++;
c1:
    if (i < o[0]) goto b1;
    R(0x40004a8) = (g[3] >> 3) | (g[0] << 26) | (g[1] << 20) | (g[2] << 23) | 0x20000000;
    R(0x40004a4) = 0x1f00c0;
    t4 = g[4] >> (4 - (g[0] == 2));
    R(0x40004ac) = t4;
    R(0x4000480) = 0x7fff;
    R(0x4000500) = 1;
    pa = (vu32 *)0x4000444;
    na = -a;
    i = 0;
    goto c2;
b2:
    {
        hh = ((s16 *)(o + 8))[i];
        *pa = 0;
        x = func_0204cd80(hh) + 4;
        R(0x4000470) = func_0204cb50(hh) - 0xc;
        R(0x4000470) = x;
        R(0x4000470) = na;
        if (i == o[2]) {
            R(0x4000488) = PK(g[0x44 / 4], g[0x24 / 4]);
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x48 / 4], g[0x28 / 4]);
            R(0x400048c) = 0x80000;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x4c / 4], g[0x2c / 4]);
            R(0x400048c) = 0x80008;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x50 / 4], g[0x30 / 4]);
            R(0x400048c) = 8;
            R(0x400048c) = 0;
        } else {
            R(0x4000488) = PK(g[0x34 / 4], g[0x14 / 4]);
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x38 / 4], g[0x18 / 4]);
            R(0x400048c) = 0x80000;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x3c / 4], g[0x1c / 4]);
            R(0x400048c) = 0x80008;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x40 / 4], g[0x20 / 4]);
            R(0x400048c) = 8;
            R(0x400048c) = 0;
        }
        R(0x4000448) = 1;
    }
    i++;
c2:
    if (i < o[0]) goto b2;
    R(0x4000504) = 0;
}
