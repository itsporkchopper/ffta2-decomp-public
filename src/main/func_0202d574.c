#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 m[16]; } M4;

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

void func_0202d574(u8 *o, s32 t)
{
    R *r = *(R **)(o + 0xec);
    s32 q = t >> 12;
    V16 vb;
    V16 va;
    V16 s;
    V16 vc;
    V16 vd;
    M4 m2;
    M4 m1;
    /*S*/
    s32 w0;
    s32 w1;
    s32 w4;
    s32 v;
    /*E*/

    va = func_ov000_01fff130((u8 *)r + 0xa4, q);
    w0 = func_ov000_01ffeff4((u8 *)r + 0x27c, q);
    w1 = func_ov000_01ffed38((u8 *)r + 0x28c, q);
    vb = func_ov000_01fff130((u8 *)r + 0x29c, q);
    if (data_021289dc->f) {
        func_ov000_01ffe94c(&va, (u8 *)data_021289dc + 0x1a4);
    }
    vc = func_ov000_01fff130((u8 *)r + 0x2d0, q);
    w4 = func_ov000_01ffeff4((u8 *)r + 0x60, q);
    if (w1 == 0) return;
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
    switch (r->a4) {
    case 0:
    case 1:
    case 2:
        v = func_ov000_01ffe35c(w1);
        break;
    case 3:
        v = *(u16 *)(o + 0x16);
        *(u16 *)(o + 0x16) = v + 1;
        if (*(u16 *)(o + 0x16) >= w1) *(u16 *)(o + 0x16) = 0;
        break;
    }
    s.y = (v << 16) / w1;
    s.x = 0;
    s.z = 0;
    func_ov000_01ffe028(&s, &m1, r->f251);
    func_020021a8(&m1, &m2, &m2);
    func_ov000_01ffd224(&m2);
    s.y = 0;
    s.z = 0;
    s.x = w0;
    func_ov000_01ffd29c(&s, o + 0x6c);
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
    *(M4 *)(o + 0x2c) = m2;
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
