#include "types.h"
typedef struct { u8 pad0[4]; u32 f4; } S;
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0x118 - 0x2c]; u32 f118; u32 f11c; } G;
typedef struct { u8 pad0[0x60]; u32 f60; } C;
extern G data_02120b20;
extern C *data_0211bac8;
extern u32 func_020082bc(void);
extern u32 func_01ff8000;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007bb8(u32, u32);
extern void func_02007bac(void);
extern void func_02007b60(u32, u32);
extern void func_02007b44(u32, u32);
extern void func_02007ba0(void);
extern void func_02007b10(void);
extern void func_020065f4(u32, void *);
extern void func_02006798(u32);
extern void func_02006738(u32);
extern void func_0200fea4(void);
extern void func_0200fe50(void);
BOOL func_0200ff74(S *a) {
    G *g = &data_02120b20;

    u32 r1;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;

    r1 = r8 = r7 = r6 = 0;
    r9 = g->f20;
    r10 = r9 & 0x1f;
    r5 = g->f24;
    if (r10 == 0) {
        if (g->f28 <= 3) r1 = 1;
    }
    if (r1 != 0) {
        u32 r0 = func_020082bc();
        u32 r3 = r9 + r5;
        u32 r2;
        r1 = 1;
        r2 = 0;
        if (r3 > (u32)&func_01ff8000) { r2 = (r9 < 0x2000000) ? r1 : 0; }
        if (r2 == 0) {
            if (r0 >= r3 || r0 + 0x4000 <= r9) r1 = 0;
        }
        if (r1 == 0) r8 = 1;
    }
    if (r8 != 0) {
        if (((g->f1c | r5) & 0x1ff) == 0) r7 = 1;
    }
    if (r7 != 0 && r5 != 0) r6 = 1;
    a->f4 = (data_0211bac8->f60 & ~0x7000000) | 0xa1000000;
    if (r6 != 0) {
        u32 irq = func_02008b2c();
        if (r5 < g->f118) {
            func_02007bb8(r9, r5);
        } else {
            func_02007bac();
        }
        if (r5 < g->f11c) {
            if (r10 != 0) {
                r9 -= r10;
                func_02007b60(r9, 0x20);
                func_02007b60(r9 + r5, 0x20);
                r5 += 0x20;
            }
            func_02007b44(r9, r5);
            func_02007ba0();
        } else {
            func_02007b10();
        }
        func_020065f4(0x80000, (void *)func_0200fea4);
        func_02006798(0x80000);
        func_02006738(0x80000);
        func_02008b40(irq);
        func_0200fe50();
    }
    return r6;
}
