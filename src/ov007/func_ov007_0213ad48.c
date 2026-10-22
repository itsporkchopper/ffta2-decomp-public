#include "types.h"
typedef struct {
    u8 pad[0x96];
    s16 f96;
    u8 pad2[0x9c - 0x98];
    s16 f9c;
    s16 f9e;
    u8 pad3[2];
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} W;
typedef struct {
    u8 pad[0x87];
    u8 f87;
    u8 pad2[0x1d6 - 0x88];
    u8 f1d6;
    u8 pad3[0x3e4 - 0x1d7];
    W *p3e4;
} S;
#define WW ((W *)w8)
extern s32 func_020b3968(W *w);
extern u16 func_0201eac8(void);
extern u16 func_0201eae8(void);
extern u32 func_020ca450(void);
extern u32 func_020ca3f8(u8 *a, u8 *b);
extern s32 func_020ca85c(void *a, u32 b, u32 c, u32 d);
extern s32 func_020ca7b4(void *a, u32 b, u32 c, u32 d);
extern void func_020b3be0(void *a, u32 b, u32 c, u32 d);
extern void func_020a2ae8(u32 a);

void func_ov007_0213ad48(S *a) {
    u8 x11, x10;
    s32 spc;
    s32 sp8;
    u32 changed = 0;
    u32 flags;
    s32 w8;
    s32 r4;
    s32 r9;
    u16 r6;
    u16 r7;
    s32 r5;
    s32 r11;
    s32 half;
    s32 v;
    s32 s16v;
    u32 e;
    if (a == 0) {
        return;
    }
    if (a->f87 != 0) {
        return;
    }
    w8 = (s32)a->p3e4;
    if (w8 == 0) {
        return;
    }
    r4 = func_020b3968((W *)w8);
    if (a->f1d6 <= r4) {
        return;
    }
    if (w8 == 0) {
        r9 = 0;
    } else {
        r9 = WW->f9e * WW->fa6 + (WW->fa8 + WW->fa2);
    }
    r6 = func_0201eac8();
    r7 = func_0201eae8();
    flags = func_020ca450();
    if (flags & 0xc) {
        if (func_020ca3f8(&x11, &x10) != 0) {
            r5 = func_020ca85c((u8 *)a + 0x8c, x11, x10, 2);
            spc = func_020ca7b4((u8 *)a + 0x8c, x11, x10, 2);
            if (r5 == 0) {
                s16v = WW->f96;
                w8 = WW->f9c;
                r11 = s16v * r4 - 0x18;
                sp8 = (r4 * r11) / w8;
                if (r9 >= w8 - r4) {
                    v = r11 - sp8;
                } else {
                    v = (r9 * r11) / w8;
                }
                e = *(u32 *)((u8 *)a + 0x90 + spc * 0x14);
                half = sp8 / 2;
                if (x10 - e > (u16)v + half + half) {
                    r6 = 0x400;
                    r5 = 2;
                } else if (x10 - e < (u16)v) {
                    r6 = 0x400;
                    r5 = 1;
                }
            }
            if (flags & 8) {
                if (r5 == 1) {
                    r7 |= 0x40;
                } else if (r5 == 2) {
                    r7 |= 0x80;
                }
            }
        }
    }
    if (r7 & 0x40) {
        if (r9 > 0) {
            if (r6 & 0x400) {
                r9 -= r4;
            } else {
                r9 -= 1;
            }
            if (r9 < 0) {
                r9 = 0;
            }
            changed = 1;
        }
    } else if (r7 & 0x80) {
        if (r9 + r4 < a->f1d6) {
            if (r6 & 0x400) {
                r9 += r4;
            } else {
                r9 += 1;
            }
            if (r9 > a->f1d6 - r4) {
                r9 = a->f1d6 - r4;
            }
            changed = 1;
        }
    }
    if (changed) {
        func_020b3be0(a->p3e4, r9, r9, 0);
        func_020a2ae8(8);
    }
}
