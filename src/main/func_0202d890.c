#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 m[16]; } M4;

typedef struct { u8 pad0[0x14]; u16 f14; u8 pad16[0x20 - 0x16]; V16 *f20; } K;
typedef struct { u8 pad0[0x4a]; u8 f4a0 : 2; } H;

typedef struct {
    u8 pad0[0x251];
    u8 f251;
    u8 pad252[0x264 - 0x252];
    u8 a0 : 2;
    u8 a2 : 2;
    u8 a4 : 2;
    u8 a6 : 2;
    u8 b0 : 5;
    u8 b5 : 1;
} R;

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 f : 1;
} G;

extern G *data_021289dc;

extern V16 func_ov000_01fff130(void *, u32);
extern s32 func_ov000_01ffeff4(void *, s32);
extern s32 func_ov000_01ffed38(void *, s32);
extern s32 func_ov000_01ffe35c(s32);
extern void func_ov000_01ffe66c(void *, void *, void *);
extern void func_ov000_01ffe94c(void *, void *);
extern void func_ov000_01ffe028(void *, void *, u32);
extern void func_02002018(void *, void *, u32, u32, u32);
extern void func_ov000_01ffe7a4(void *, void *, void *);
extern void func_020021a8(void *, void *, void *);
extern s32 func_ov000_01ffe3bc(s32);
extern void func_ov000_01ffd224(void *);
extern void func_ov000_01ffd29c(void *, void *);
extern void func_ov000_01ffe4d8(void *);
extern void func_ov000_01ffe444(void *, s32);
extern void func_0202c0e8(void *);

extern void func_02009650(void *, void *, u32);
extern void func_02001ec0(void *);
extern u32 func_02013f88(void);
extern u32 func_02002cc0(u32, u32);

#pragma opt_propagation off
#pragma opt_lifetimes off
void func_0202d890(u8 *o, s32 t)
{
    V16 vb;
    V16 va;
    V16 s;
    V16 b;
    V16 vc;
    V16 vd;
    M4 m2;
    M4 m1;
    /*S*/
    /*S*/
    R *r;
    s32 idx;
    K *p2;
    s32 q;
    s32 w;
    s32 w4;
    H *h;
    K *p;
    K *p1;
    K *n;
    u32 v;
    /*E*/

    r = *(R **)(o + 0xec);
    q = t >> 12;

    va = func_ov000_01fff130((u8 *)r + 0xa4, q);
    vb = func_ov000_01fff130((u8 *)r + 0x27c, q);
    if (data_021289dc->f) {
        func_ov000_01ffe94c(&va, (u8 *)data_021289dc + 0x1a4);
    }
    vc = func_ov000_01fff130((u8 *)r + 0x2b0, q);
    w4 = func_ov000_01ffeff4((u8 *)r + 0x60, q);
    func_ov000_01ffe028(&vb, &m2, r->f251);
    func_02002018(&m2, &m2, vc.x, vc.y, vc.z);
    switch (r->a6) {
    case 1:
    case 2:
        break;
    case 3:
        func_ov000_01ffe66c(&m1, o + 0x11c, o + 0x12c);
        func_020021a8(&m2, &m1, &m2);
    }
    func_ov000_01ffd224(&m2);
    idx = 0;
    p2 = 0;
    h = *(H **)(o + 0xf0);
    w = func_ov000_01ffeff4((u8 *)r + 0x2e4, q);
    if (w != 0) {
        p1 = ((K **)((u8 *)r + 0x324))[w];
        idx = w;
        if (p1 != 0) {
            n = ((K **)((u8 *)r + 0x324))[w + 1];
            if (n != 0) {
                w = w - idx;
                if (p1->f14 <= n->f14) p2 = n;
            }
        }
    }
    p = ((K **)((u8 *)r + 0x324))[idx];
    if (p == 0) {
        s.x = 0;
        s.y = 0;
        s.z = 0;
    } else {
        switch (r->a4) {
        case 0:
        case 1:
            return;
        case 2:
        default:
            v = func_02002cc0(func_02013f88(), p->f14);
            break;
        case 3:
            v = *(u16 *)(o + 0x16);
            *(u16 *)(o + 0x16) = v + 1;
            if (*(u16 *)(o + 0x16) >= p->f14) *(u16 *)(o + 0x16) = 0;
            break;
        }
        if (p2 != 0) {
            s = p->f20[v];
            b = p2->f20[v];
            func_ov000_01ffe444(&s, 0x1000 - w);
            func_ov000_01ffe444(&b, w);
            func_ov000_01ffe94c(&s, &b);
        } else {
            s = p->f20[v];
        }
    }
    if (h->f4a0 != 0) {
        func_02009650(&s, o + 0x6c, 0);
        func_02001ec0(&m2);
    } else {
        func_ov000_01ffd29c(&s, o + 0x6c);
    }
    vd = func_ov000_01fff130((u8 *)r + 0x70, q);
    func_ov000_01ffe94c(o + 0x6c, &vd);
    switch (r->a2) {
    case 0:
        func_ov000_01ffe028(&va, &m2, r->f251);
        break;
    case 1:
        func_ov000_01ffe028(&va, &m1, r->f251);
        func_020021a8(&m1, &m2, &m2);
        break;
    case 2:
        func_ov000_01ffe4d8(o + 0x11c);
        func_ov000_01ffe7a4(&m1, o + 0x11c, o + 0x12c);
        func_ov000_01ffe028(&va, &m2, (*(R **)(o + 0xec))->f251);
        func_020021a8(&m2, &m1, &m2);
        break;
    }
    func_02009650(&m2, o + 0x2c, 0x40);
    func_0202c0e8(o);
    func_ov000_01ffd224(o + 0x2c);
    if (r->b5) {
        s.x = 0x1000;
        s.y = 0;
        s.z = 0;
        func_ov000_01ffd29c(&s, o + 0x7c);
        func_ov000_01ffe4d8(o + 0x7c);
        func_ov000_01ffe444(o + 0x7c, w4);
    } else {
        s.x = w4;
        s.y = 0;
        s.z = 0;
        func_ov000_01ffd29c(&s, o + 0x7c);
    }
}
