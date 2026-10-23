#include "types.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u8 f1c;
    u8 f1d;
    u8 pad1e[2];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
} Q;

static inline u32 tex(s32 hv, s32 lv)
{
    s32 h = (hv << 8) >> 16;
    s32 l = (lv << 8) >> 16;
    return (u16)l | ((u16)h << 16);
}

static inline u32 vtx(s32 hv, s32 lv)
{
    s32 h = (hv << 4) >> 16;
    s32 l = (lv << 4) >> 16;
    return (u16)l | ((u16)h << 16);
}

#define W(a) (*(vu32 *)(a))

void func_02085df8(Q *q)
{
    if (q->f20 == 0) {
        W(0x040004a8) = 0x20000000;
    } else {
        u32 v = (q->f20 << 26) | (q->f2c >> 3);
        v = v | (q->f24 << 20) | (q->f28 << 23);
        W(0x040004a8) = v | 0x30000 | 0x20000000;
        W(0x040004ac) = q->f30 >> (4 - (q->f20 == 2));
    }
    if (q->f1d == 0) {
        q->f1d = 0x1c;
    }
    W(0x040004a4) = (q->f1d << 24) | 0xc0 | (q->f1c << 16);
    W(0x04000440) = 1;
    W(0x04000444) = 0;
    {
        s32 a = q->f4;
        s32 b = q->f8;
        s32 y = q->f2;
        s32 x = q->f0;
        s32 z;
        W(0x04000470) = x;
        z = -a;
        W(0x04000470) = y;
        z = z + b;
        W(0x04000470) = z;
    }
    W(0x04000500) = 1;
    W(0x04000480) = q->f14;
    if (q->f20 != 0) {
        W(0x04000488) = tex(q->f44, q->f34);
    }
    W(0x0400048c) = 0;
    W(0x0400048c) = 0;
    W(0x04000480) = q->f16;
    if (q->f20 != 0) {
        W(0x04000488) = tex(q->f48, q->f38);
    }
    W(0x0400048c) = vtx(q->f10, 0);
    W(0x0400048c) = 0;
    W(0x04000480) = q->f18;
    if (q->f20 != 0) {
        W(0x04000488) = tex(q->f4c, q->f3c);
    }
    W(0x0400048c) = vtx(q->f10, q->fc);
    W(0x0400048c) = 0;
    W(0x04000480) = q->f1a;
    if (q->f20 != 0) {
        W(0x04000488) = tex(q->f50, q->f40);
    }
    W(0x0400048c) = vtx(0, q->fc);
    W(0x0400048c) = 0;
    W(0x04000504) = 0;
    W(0x04000448) = 1;
}
