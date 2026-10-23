#include "types.h"
#define R(a) (*(vu32 *)(a))

extern u8 data_0211c390[];
extern struct { u16 a; u16 b; } data_021299e0;
extern const s16 data_02114774[];
extern u8 *func_020a370c(void *p);
extern u16 *func_020a38e8(u8 *p, s32 n);
extern s32 func_020a37dc(u8 *p, s32 n);

typedef struct { u8 p0[0x10]; s16 f10; s16 f12; u16 f14; } O;

void func_0204f6c0(O *o, s32 a1, s32 a2)
{
    u8 *g;
    u16 *t;
    s32 x, y, z, w;
    u32 c;
    s32 off;
    s32 sn, ang, v, h;

    g = func_020a370c(data_0211c390);
    t = func_020a38e8(g, 2);
    x = (t ? t[0] : 0) << 12;
    y = (t ? t[1] : 0) << 12;
    z = (t ? t[2] : 0) << 12;
    w = t ? t[3] : 0;
    R(0x40004a8) = ((u32)g[6] << 26) | (*(u32 *)(g + 0x38) >> 3) | ((u32)g[0x10] << 20) | ((u32)g[0x11] << 23) | 0x20000000;
    R(0x40004a4) = 0x1f00c0;
    R(0x40004ac) = (func_020a37dc(g, 0) + *(u16 *)(g + 0x12)) >> (4 - (g[6] == 2));
    R(0x4000480) = 0x7fff;
    R(0x4000444) = 0;
    off = 0;
    if (a1 != 0) off = 0x40;
    if (a2 == 1 || a2 == 3) c = 0x14;
    else c = (u8)(0 + off);
    data_021299e0.b += 0x7d0;
    ang = data_021299e0.b;
    sn = data_02114774[(ang >> 4) * 2];
    v = (s32)(((s64)(sn + 0x1000) * 0x1800 + 0x800) >> 12);
    h = ((s32)o->f14 - off - 0x14);
    h = h / 2;
    R(0x4000470) = c + o->f10 + h - (z >> 13);
    R(0x4000470) = o->f12 + 0x32 + ((v >> 12) & 0xff);
    R(0x4000470) = 0x800 - 0x990;
    R(0x4000500) = 1;
    {
        s32 X = ((x << 8) >> 16);
        s32 Y = ((y << 8) >> 16);
        s32 YW = (((y + (w << 12)) << 8) >> 16);
        s32 XZ = (((x + z) << 8) >> 16);
        R(0x4000488) = (u16)X | ((u32)(u16)Y << 16);
        R(0x400048c) = 0;
        R(0x400048c) = 0;
        R(0x4000488) = (u16)X | ((u32)(u16)YW << 16);
        R(0x400048c) = 0x100000;
        R(0x400048c) = 0;
        R(0x4000488) = (u16)XZ | ((u32)(u16)YW << 16);
        R(0x400048c) = 0x100010;
        R(0x400048c) = 0;
        R(0x4000488) = (u16)XZ | ((u32)(u16)Y << 16);
        R(0x400048c) = 0x10;
        R(0x400048c) = 0;
    }
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
