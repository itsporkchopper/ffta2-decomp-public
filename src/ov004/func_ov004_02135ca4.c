#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;
extern s8 data_ov004_0213dd80[];
extern s8 data_021318a6[];
extern u8 *func_020b1084(void *a, u32 b, s32 c, void *d);
extern u8 *func_020b1888(void *a, s32 b);
extern void func_020b278c(void *self, s32 a, s32 b, u32 c, u32 d);
extern void func_020b25c8(void *self);
extern void func_020b2910(void *self);
extern void func_020b293c(void *self);
extern s32 func_020b27f8(void *self, s32 a);
extern void func_ov004_02134510(s32 a);
extern void func_ov004_021357c8(u8 *self, s16 x, s32 pal, u32 tile, s32 value, s32 flag);
extern void func_ov004_02135920(u8 *self, s16 x, s16 y, u32 p, s32 n);
extern void func_ov004_021359d8(u8 *self, s32 a, s32 b, s32 c);
extern void func_ov004_02135a2c(u8 *self, s32 a, s32 b, s32 c);
extern void func_ov004_02135b34(u8 *self);
extern void func_ov004_02138430(int a, int b, u8 *c, int d, int e, int f, int g);
extern void func_020a4600(u32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);

#define Q (data_ov004_0213e0c8.q)
#define W32(o) (*(s32 *)(Q + (o)))

#pragma opt_strength_reduction off
s32 func_ov004_02135ca4(u8 *self, s32 *msg)
{
    switch (*msg) {
    case 1: {
        u8 *r;
        u8 *t;
        u32 arg = *(u32 *)(Q + 0x24);
        if (self == 0) {
            r = 0;
        } else {
            r = func_020b1084(self + 0x24, arg, 0, self);
        }
        t = func_020b1888(self + 0x24, 0x1e);
        W32(0x9a4) = *(s16 *)(t + 0xc);
        func_020b278c(self, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 0xa));
        if (self != 0) self[0x6b] = 1;
        func_020b25c8(self);
        break;
    }
    case 0xb: {
        s32 k;
        s32 flag18;
        s32 base;
        s32 sp24;
        s32 v14, v10;
        if (*(u32 *)(Q + 0x40) != 0 && *(u32 *)(Q + 0x44) != 0) {
            k = 0;
            goto kc;
        kb:
            {
                u8 *ent;
                s32 i;
                s32 cnt;
                s32 j;
                s32 x;
                s32 n;
                ent = Q + 0x114 + k * 0x118;
                flag18 = 0;
                if (*(s8 *)(ent + 0x10) == 0) goto kn;
                func_020b2910(self);
                base = (k * 0x1a + 0xe) << 12;
                j = 0;
                cnt = 0;
                x = 0x24000;
                goto ac;
            ab:
                cnt++;
                *(s32 *)(Q + j * 8 + 0x7a4) = x;
                x += 0x6000;
                *(s8 *)(Q + j * 8 + 0x7a8) = 0;
                j++;
            ac:
                if (cnt < *(s8 *)(ent + 0x12)) goto ab;
                if (k == 0) {
                    s32 f = 0;
                    i = 0;
                    goto fc;
                fb:
                    if (*(s8 *)(ent + i * 16 + 0x18) != 0) f = 1;
                    i++;
                fc:
                    if (i < 0x10) goto fb;
                    if (f == 0) {
                        n = data_ov004_0213dd80[W32(0x68)];
                        if (n != 0) {
                            i = 0;
                            goto bc;
                        bb:
                            *(s32 *)(Q + j * 8 + 0x7a4) = x;
                            x += 0x6000;
                            *(s8 *)(Q + j * 8 + 0x7a8) = 1;
                            j++;
                            i++;
                        bc:
                            if (i < n) goto bb;
                            flag18 = n;
                            v14 = x / 4096;
                            v10 = base / 4096;
                        }
                    }
                }
                if (W32(0x9a0) == 0) {
                    u8 *e2 = ent + 0x18;
                    sp24 = 0x8008 - 1;
                    i = 0;
                    goto ic;
                ib:
                    {
                        u8 *q = e2 + i * 16;
                        if (*(s8 *)(e2 + i * 16) == 0) goto in;
                        if (*(s32 *)(q + 0xc) != 0) {
                            *(s32 *)(q + 0xc) -= 1;
                            goto in;
                        }
                        if (x < *(s32 *)(q + 4)) {
                            s32 t = *(s32 *)(q + 8) + 0x200;
                            *(s32 *)(q + 8) = t;
                            *(s32 *)(q + 4) = *(s32 *)(q + 4) - t;
                        }
                        if (x >= *(s32 *)(q + 4)) {
                            *(s32 *)(q + 4) = x;
                            *q = 0;
                            *(s8 *)(ent + 0x12) = *(s8 *)(ent + 0x12) + 1;
                            if (W32(0x9f0) == 0) {
                                if (i == 0) func_ov004_02134510(sp24);
                                else func_ov004_02134510(0x8008);
                            }
                        }
                        *(s32 *)(Q + j * 8 + 0x7a4) = *(s32 *)(q + 4);
                        *(s8 *)(Q + j * 8 + 0x7a8) = 0;
                        j++;
                    }
                in:
                    i++;
                ic:
                    if (i < 0x10) goto ib;
                }
                x = base / 4096;
                func_ov004_021357c8(self, 0x1a, (s16)(x + 0xd), (s16)(k * 0xc8 + 0x64), *(s8 *)(ent + 0x12), 0);
                if (k == 0 && flag18 != 0 && W32(0x68) != 4) {
                    s32 r4 = v14;
                    if (r4 >= 0xc0) {
                        r4 -= 0x36;
                        func_ov004_02135a2c(self, (s16)r4, (s16)v10, 0xfa0);
                    } else {
                        func_ov004_021359d8(self, (s16)r4, (s16)v10, 0xfa0);
                    }
                    func_ov004_02135920(self, (s16)(r4 + 0x10), (s16)(v10 + 0x1d), 0xfa0, W32(0x68));
                    func_ov004_021357c8(self, (s16)(r4 + 0x2c), (s16)(v10 + 0x2c), 0x1388,
                                        **(u8 **)(ent + W32(0x68) * 4), 0);
                }
                {
                    s32 m = 0, c1 = 1;
                    goto mc;
                mb:
                    {
                        u8 *e = Q + m * 8;
                        s32 xx = *(s32 *)(e + 0x7a4);
                        s32 fl = *(s8 *)(e + 0x7a8);
                        u32 tex;
                        s32 pl;
                        if (fl == 0) {
                            tex = *(u32 *)(Q + 0x40);
                            pl = 0;
                        } else {
                            tex = *(u32 *)(Q + 0x44);
                            pl = c1;
                        }
                        func_020a4600(tex, (s16)((xx / 4096) << 4), (s16)x, 0, 0, (pl + 1) & 0xff, 0x1f, *(u32 *)(self + 0x44));
                        if (fl != 0) c1++;
                    }
                    m++;
                mc:
                    if (m < j) goto mb;
                }
                func_020b293c(self);
            }
        kn:
            k++;
        kc:
            if (k < 6) goto kb;
        }
        if (*(u32 *)(Q + 0x48) != 0) {
            s32 k2 = 0;
            goto k2c;
        k2b:
            {
                u8 *g = Q;
                s32 v = *(s32 *)(g + k2 * 4 + 0xd0);
                if (v >= 0) {
                    s32 d = (v * 0xd1) / *(s32 *)(g + 0x64);
                    func_020a4600(*(u32 *)(g + 0x48), (s16)(*(s32 *)(g + 0x9a4) - 8 + d), 0xa9, (s16)0x3e8, 0, 1, 0x1f, *(u32 *)(self + 0x44));
                }
            }
            k2++;
        k2c:
            if (k2 < 8) goto k2b;
        }
        func_ov004_02135b34(self);
        {
            u8 *e4 = *(u8 **)(Q + 0x954) + data_021318a6[0] * 0x1c;
            func_ov004_02138430(e4[0xa], e4[0x12], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xb], e4[0x13], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xc], e4[0x14], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xd], e4[0x15], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xe], e4[0x16], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0xf], e4[0x17], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0x10], e4[0x18], self, 0xb2, 0xd1, 0xd, 0x1388);
            func_ov004_02138430(e4[0x11], e4[0x19], self, 0xb2, 0xd1, 0xd, 0x1388);
        }
        break;
    }
    default:
        return func_020b27f8(self, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
