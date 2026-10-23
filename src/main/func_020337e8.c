#include "types.h"
typedef struct { u32 w[4]; } V16;
extern void func_ov000_01fff130(void *out, void *in, s32 s);
extern s32 func_ov000_01ffed38(void *in, s32 s);
extern s32 func_ov000_01fff668(void *in, s32 s);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe9b4(void *a, void *b);
extern void func_ov000_01ffeb28(void *a, void *b, void *c);
extern void func_ov000_01ffe028(void *a, void *b, s32 c);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern void func_020021a8(void *a, void *b, void *c);
extern void func_02002018(void *a, void *b, s32 c, s32 d, s32 e);
extern void func_0202fc14(s32 a, void *o);

typedef struct {
    u8 p0[0x30]; u8 p30[0x48 - 0x30];
    u8 f48; u8 f49_p : 2; u8 f49_c : 1; u8 f49_b : 1; u8 f49_x : 1; u8 f49_a : 3;
    u8 f4a[4]; u8 f4e;
} Q;

typedef struct {
    u8 p0[0x8]; u8 *f8; u8 p9[0x10 - 0xc]; u8 *q;
    u8 p14[0x28 - 0x14]; s32 f28;
} O;

void func_020337e8(u8 *o)
{
    V16 t28, t18, t8;
    u8 *q = *(u8 **)(o + 0x10);
    s32 x, c;
    volatile s32 dead;
    if (*(u8 *)(q + 0x4e) == 0) {
        *(V16 *)(o + 0x238) = *(V16 *)(o + 0x40);
    } else {
        func_ov000_01fff130(&t28, q + 0x13c, *(s32 *)(o + 0x28));
        *(V16 *)(o + 0x238) = t28;
        func_ov000_01ffe94c(o + 0x238, o + 0x40);
    }
    *(s32 *)(o + 0x24c) = func_ov000_01ffed38(q + 0xfc, *(s32 *)(o + 0x28));
    x = *(s32 *)(o + 0x28) - *(u16 *)(o + 0x254);
    if (x < 0) x = 0;
    c = func_ov000_01fff668(q + 0x50, x);
    *(s32 *)(o + 0x248) = c;
    dead = c;
    if (*(s32 *)(o + 0x1d0) != 0x10101010) {
        func_ov000_01ffeb28(o + 0x248, o + 0x248, o + 0x1d0);
    }
    if (((Q *)q)->f49_a != 0) {
        c = func_ov000_01ffed38(q + 0x30, *(s32 *)(o + 0x28));
        if (c != 100) {
            o[0x24b] = (o[0x24b] * c) / 100;
        }
    }
    *(s32 *)(o + 0x1d4) = *(s32 *)(o + 0x248);
    if ((((u32)*(u16 *)(q + 0x12c) << 26) >> 31) == 0) {
        func_ov000_01fff130(&t18, q + 0x94, *(s32 *)(o + 0x28));
        *(V16 *)(o + 0xf0) = t18;
        if (((Q *)q)->f49_b) {
            func_ov000_01ffe94c(o + 0xf0, o + 0xc0);
        }
    }
    if (o[0x25d] == 1) {
        s32 v = *(s32 *)(o + 0xf8); *(s32 *)(o + 0xf8) = -v; *(s32 *)(o + 0xf8) += 0xff; *(s32 *)(o + 0xf8) += 0x7f00;
    }
    func_ov000_01fff130(&t8, q + 0xc8, *(s32 *)(o + 0x28));
    *(V16 *)(o + 0x100) = t8;
    if (((Q *)q)->f49_c) {
        func_ov000_01ffe9b4(o + 0x100, o + 0xe0);
    }
    func_ov000_01ffe028(o + 0xf0, o + 0x1f8, q[0x48]);
    if (*(u8 **)(o + 8)) {
        func_ov000_01ffd224(*(u8 **)(o + 8));
        func_ov000_01ffd29c(o + 0x238, o + 0x238);
        func_020021a8(o + 0x1f8, *(u8 **)(o + 8) + 0x40, o + 0x1f8);
    }
    func_02002018(o + 0x1f8, o + 0x1f8, *(s32 *)(o + 0x100), *(s32 *)(o + 0x104), *(s32 *)(o + 0x108));
    *(V16 *)(o + 0x228) = *(V16 *)(o + 0x238);
    *(s32 *)(o + 0x234) = 0x1000;
    *(V16 *)(o + 0x60) = *(V16 *)(o + 0x50);
    *(V16 *)(o + 0x50) = *(V16 *)(o + 0x238);
    func_0202fc14(2, o);
}
