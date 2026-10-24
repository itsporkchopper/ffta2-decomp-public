#include "types.h"
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_020e0cf0(s32 a);
extern void func_020e0ac0(s32 a, s32 b, s32 c, s32 d);
extern void func_020e0bfc(s32 a, s32 b);
extern u32 func_02055ab0(void *p, u8 *q);
extern void func_0205668c(u32 a, s32 b);
extern void func_020566d4(u32 a, s32 b);
extern void func_020538e0(u32 a);
extern s32 func_0208a674(u8 *p, s32 i);
extern s32 (*const data_0211aa08[])(void *self, void *w, u8 *b);
extern struct { u16 h; u16 p; } data_02131130[];
extern struct { u8 b; u8 p[3]; } data_02131132[];
typedef struct {
    u8 pad0[0x5ac];
    u32 f5ac;
    u8 pad1[0x7de - 0x5b0];
    u16 h7de;
} Dummy;
typedef struct {
    u8 pad0[0x84];
    u32 f84;
    u8 pad1[0x5ac - 0x88];
    u32 f5ac;
    u8 pad2[0x7de - 0x5b0];
    u16 h7de;
    u16 pad7e0;
} S;
typedef struct {
    u8 pad0[0x7e0];
    u32 lo : 8;
    u32 id : 7;
} IdBits;
typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    s16 h16;
    u8 pad18[3];
    u8 b1b;
    u8 b1c;
    u8 pad1d[3];
    u32 w20;
    u32 w24;
    u8 pad28[0x38 - 0x28];
    u8 b38;
    u8 pad39[0x48 - 0x39];
    union {
        u32 w;
        struct { u32 f0 : 1; } b;
    } w48;
} L;
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 func_020be910(u8 *self0, s32 flag)
{
    u8 *self;
    s32 idx;
    s32 r7;
    s32 val;
    L l;
    u8 *p;
    s32 r;
    s32 r6;
    self = self0;
    p = self + 0x88;
    r6 = 0xb0;
    func_02009594(&l, 0, 0x4c);
    l.w20 = 0;
    l.w24 = 0;
    func_02009594(p, 0, 0x510);
    p[0x50c] |= 2;
    *(u32 *)(p + 0x508) = 5;
    l.w4 = 1;
    l.w8 = 1;
    l.wc = 3;
    r = func_020e0cf0(0x10);
    if (r == 0 || r >= 5) {
        func_020e0ac0(0, 0x10, 0x233b, 0);
    }
    if (((IdBits *)self)->id == 0) {
        r = func_020e0cf0(0x20);
        if (r == 0 || r >= 5) {
            func_020e0ac0(0, 0x20, 0x23a4, 1);
            func_020e0bfc(0x20, (*(u32 *)(self + 0x5ac) & 1) != 0);
            r6 = 0xa0;
        }
    }
    l.h14 = 0;
    l.h16 = r6 - 0xc4;
    r7 = data_0211aa08[((IdBits *)self)->id](self, &l, p);
    if (flag == 0) l.w48.b.f0 = 1;
    l.w48.w |= 0xe;
    *(u16 *)(self + 0x7de) = r7;
    p[0] = r7;
    idx = 0;
    val = 0;
    r6 = 0;
    goto c1;
b1:
    {
        flag = ((IdBits *)self)->id;
        if (*(u16 *)(p + r6 * 2 + 0x408) == data_02131130[flag].h) {
            idx = r6 & 0xff;
            val = data_02131132[flag].b;
            goto d1;
        }
        r6++;
    }
c1:
    if (r6 < r7) goto b1;
d1:
    l.b1b = idx;
    l.b1c = val;
    r6 = 0x48;
    l.b38 = r6;
    *(u32 *)(self + 0x84) = func_02055ab0(&l, p);
    r6 = 0;
    goto c2;
b2:
    if (func_0208a674(self + 0x3c4 + 0x400, r6) != 0) func_0205668c(*(u32 *)(self + 0x84), r6 & 0xff);
    r6++;
c2:
    if (r6 < r7) goto b2;
    r6 = ((IdBits *)self)->id;
    if (r6 != 0xc && r6 != 0xb && r6 != 6) goto other;
    func_020566d4(*(u32 *)(self + 0x84), 2);
    goto fin;
other:
    func_020566d4(*(u32 *)(self + 0x84), 0x102);
fin:
    func_020538e0(*(u32 *)(self + 0x84));
    return 1;
}
