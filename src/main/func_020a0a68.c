#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
typedef struct { u16 a, b, c, d; } R;
typedef struct { u8 p0[6]; u8 f6; u8 p7[9]; u8 f10; u8 f11; u8 p12[0x26]; u32 f38; } T;
extern const u8 data_0211cf20[];
extern T *func_020a370c(const void *p);
extern R *func_020a38e8(T *t, s32 i);
extern u32 func_020a37dc(T *t, s32 z);
static inline void Tr(s32 x, s32 y, s32 z) { *(vu32 *)0x4000470 = x; *(vu32 *)0x4000470 = y; *(vu32 *)0x4000470 = z; }
void func_020a0a68(u32 *pt) {
    T *t;
    R *r;
    u32 r4, r5, r6, r7, r10;
    u32 v;
    s16 x0, y0, x1, y1, h;
    t = func_020a370c(data_0211cf20);
    r = func_020a38e8(t, 0);
    r4 = r ? r->a : 0;
    r5 = r ? r->b : 0;
    r6 = r ? r->c : 0;
    r7 = r ? r->d : 0;
    *(vu32 *)0x40004a8 = (t->f38 >> 3) | (t->f6 << 26) | (t->f10 << 20) | (t->f11 << 23) | 0x20000000;
    r10 = t->f6;
    v = func_020a37dc(t, 0);
    *(vu32 *)0x40004ac = v >> (4 - (r10 == 2 ? 1 : 0));
    *(vu32 *)0x40004a4 = 0x1f00c0;
    *(vu32 *)0x4000480 = 0x7fff;
    h = r7;
    x0 = r4 << 4;
    x1 = (r4 + r6) << 4;
    y0 = r5 << 4;
    y1 = (r5 + r7) << 4;
    *(vu32 *)0x4000440 = 1;
    *(vu32 *)0x4000444 = 0;
    Tr(pt[0] - (r6 >> 1), pt[1], 0x7b94c);
    *(vu32 *)0x4000500 = 1;
    *(vu32 *)0x4000488 = (u16)x0 | ((u16)y0 << 16);
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000488 = (u16)x0 | ((u16)y1 << 16);
    *(vu32 *)0x400048c = (u16)h << 16;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000488 = (u16)x1 | ((u16)y1 << 16);
    *(vu32 *)0x400048c = ((u16)h << 16) | (u16)r6;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000488 = (u16)x1 | ((u16)y0 << 16);
    *(vu32 *)0x400048c = (u16)r6;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000504 = 0;
    *(vu32 *)0x4000448 = 1;
}
