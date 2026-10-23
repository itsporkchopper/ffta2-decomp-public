#include "types.h"
#pragma opt_strength_reduction off
#define R(a) (*(vu32 *)(a))

extern void func_02009594(void *p, int v, int n);
extern void func_02085df8(void *p);
extern u8 func_ov000_01ffcf68(void);

typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; } Fl;

typedef struct {
    u8 p0[0xc]; s32 fc; s16 f10; s16 f12; u16 f14; u8 f16; u8 pad17;
    u8 ent[0x168];
    s32 f180; s32 f184; s32 f188; u32 f18c; u32 f190; u8 p194[2]; u8 f196; u8 f197;
    u8 p198[0xc]; s32 f1a4; s32 f1a8; s16 f1ac; u8 p1ae[2]; s32 f1b0; u8 p1b4[0x58]; s32 f20c;
    u8 p210[0x60]; Fl fl270;
    u8 p274[0x10c]; s32 f380; u8 p384[0x2fc]; s32 f680;
} O;

static inline u32 PK(u32 hi, u32 lo)
{
    s32 h = (s32)(hi << 8) >> 16;
    s32 l = (s32)(lo << 8) >> 16;
    return (u32)(u16)l | ((u32)(u16)h << 16);
}

void func_0204e4ac(O *o, s32 a)
{
    s32 f = 0;
    s32 j;
    s16 A[9];
    s16 B[9];
    u8 buf[0x54];
    s32 sc;
    s32 px, py;

    if (o->fl270.b2 == 0) return;
    R(0x4000440) = 1;
    R(0x4000444) = f;
    if (o->fl270.b8 == 1) {
        func_02009594(buf, 0, 0x54);
        *(s32 *)(buf + 0x20) = 0;
        *(s32 *)(buf + 4) = 0xfa;
        *(s32 *)(buf + 0xc) = 0x100000;
        *(s16 *)(buf + 0x14) = 0;
        *(s16 *)(buf + 0x16) = 0;
        *(s16 *)(buf + 0x18) = 0;
        *(s16 *)(buf + 0x1a) = 0;
        *(s32 *)(buf + 0x10) = 0xc0000;
        buf[0x1c] = o->f197;
        buf[0x1d] = func_ov000_01ffcf68();
        func_02085df8(buf);
    }
    sc = o->f1a8;
    px = (((o->f14 >> 1) * (0x1000 - sc)) + (o->f10 << 12)) >> 12;
    py = (((o->f16 >> 1) * (0x1000 - sc)) + (o->f12 << 12)) >> 12;
    R(0x4000470) = px;
    R(0x4000470) = py;
    R(0x4000470) = 0;
    switch (o->fc) {
    case 1:
        if (o->f380 != 1 || o->f1a4 == 3 || o->f1a4 >= 7) f = 1;
        break;
    case 2:
        if (o->f680 != 3 || o->f1a4 == 3 || o->f1a4 >= 7) f = 1;
        break;
    default:
        f = 1;
        break;
    }
    if (f != 0 && o->f1b0 > 1) func_02085df8((u8 *)o + 0x1b4);
    if (f != 0 && o->f20c > 1) func_02085df8((u8 *)o + 0x210);
    R(0x4000470) = 0;
    R(0x4000470) = 0;
    R(0x4000470) = -a;
    R(0x40004a8) = (o->f180 << 26) | (o->f18c >> 3) | (o->f184 << 20) | (o->f188 << 23) | 0x30000 | 0x20000000;
    R(0x40004ac) = o->f190 >> (4 - (o->f180 == 2));
    R(0x40004a4) = 0x1b0000c0 | (o->f196 << 16);
    R(0x4000480) = (u16)o->f1ac;
    R(0x4000500) = 1;
    j = 0;
    goto cond;
body:
    {
        u8 *e = o->ent + j * 0x28;
        s32 lr, r6, k;
        if (e[0] == 0) goto out;
        R(0x4000444) = 0;
        sc = o->f1a8;
        if (sc == 0x1000) {
            R(0x4000470) = e[1];
            R(0x4000470) = e[2];
            R(0x4000470) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x18), *(u32 *)(e + 8));
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x1c), *(u32 *)(e + 0xc));
            R(0x400048c) = e[6] << 16;
            R(0x400048c) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x20), *(u32 *)(e + 0x10));
            R(0x400048c) = (e[6] << 16) | e[5];
            R(0x400048c) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x24), *(u32 *)(e + 0x14));
            R(0x400048c) = e[5];
            R(0x400048c) = 0;
        } else {
            A[j] = (e[5] * sc) >> 12;
            B[j] = (e[6] * sc) >> 12;
            lr = o->ent[1 - 0x18 + 0x18];
            lr = *((u8 *)o + 0x19);
            r6 = *((u8 *)o + 0x1a);
            if (j < 3) {
                for (k = 0; k < j; k++) lr += A[k];
            } else if (j < 6) {
                for (k = 3; k < j; k++) lr += A[k];
                r6 += B[0];
            } else {
                for (k = 6; k < j; k++) lr += A[k];
                r6 += B[0] + B[3];
            }
            R(0x4000470) = lr;
            R(0x4000470) = r6;
            R(0x4000470) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x18), *(u32 *)(e + 8));
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x1c), *(u32 *)(e + 0xc));
            R(0x400048c) = (u16)B[j] << 16;
            R(0x400048c) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x20), *(u32 *)(e + 0x10));
            R(0x400048c) = ((u16)B[j] << 16) | (u16)A[j];
            R(0x400048c) = 0;
            R(0x4000488) = PK(*(u32 *)(e + 0x24), *(u32 *)(e + 0x14));
            R(0x400048c) = (u16)A[j];
            R(0x400048c) = 0;
        }
        R(0x4000448) = 1;
        j++;
    }
cond:
    if (j < 9) goto body;
out:
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
