#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct {
    u8 pad0[0x48]; u8 f48;
    u8 f49_a : 2; u8 f49_b : 1; u8 f49_c : 1;
    u8 pad49 : 4;
    u8 f4a_a : 2; u8 f4a_m : 3; u8 pad4a : 3;
    u8 f4b_a : 1; u8 f4b_b : 1;
} Q;
typedef struct { u8 pad0[8]; u8 *f8; u8 pad1[4]; Q *q; } O;
typedef struct { s32 s4; V16 v8; V16 v18; V16 v28; M64 m38; } W;
extern void func_ov000_01fff130(void *out, void *in, s32 s);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe9b4(void *a, void *b);
extern s32 func_ov000_01ffed38(void *p, s32 n);
extern s32 func_ov000_01fff668(void *p, s32 n);
extern void func_ov000_01ffeb28(void *a, void *b, void *c);
extern void func_ov000_01ffe028(void *a, void *b, s32 c);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern void func_020021a8(void *a, void *b, void *c);
extern void func_02002018(void *a, void *b, s32 c, s32 d, s32 e);
extern void func_02031740(void *ret, void *o);
extern void func_02031788(void *ret, void *o, void *b, void *a);
extern void func_0202fc14(s32 a, void *o);

#define F(T, off) (*(T *)((u8 *)o + (off)))
#define S(off) F(s32, off)

void func_02032ce4(O *o)
{
    W w;
    Q *q = o->q;
    s32 r;
    s32 k;
    func_ov000_01fff130(&w.v28, (u8 *)q + 0x94, S(0x28));
    F(V16, 0xf0) = w.v28;
    if (q->f49_c) func_ov000_01ffe94c((u8 *)o + 0xf0, (u8 *)o + 0xc0);
    func_ov000_01fff130(&w.v18, (u8 *)q + 0xc8, S(0x28));
    F(V16, 0x100) = w.v18;
    if (o->q->f49_b) func_ov000_01ffe9b4((u8 *)o + 0x100, (u8 *)o + 0xe0);
    func_ov000_01fff130(&w.v8, (u8 *)q + 0xfc, S(0x28));
    F(V16, 0x1f8) = w.v8;
    S(0x24c) = func_ov000_01ffed38((u8 *)q + 0x140, S(0x28));
    r = func_ov000_01fff668((u8 *)q + 0x50, S(0x28));
    S(0x208) = r;
    k = S(0x1d0);
    w.s4 = r;
    if (k != 0x10101010) func_ov000_01ffeb28((u8 *)o + 0x208, (u8 *)o + 0x208, (u8 *)o + 0x1d0);
    r = func_ov000_01ffed38((u8 *)q + 0x30, S(0x28));
    if (r != 100) F(u8, 0x20b) = F(u8, 0x20b) * r / 100;
    S(0x1d4) = S(0x208);
    func_ov000_01ffe028((u8 *)o + 0xf0, (u8 *)o + 0x20c, q->f48);
    func_ov000_01ffe94c((u8 *)o + 0x1f8, (u8 *)o + 0x40);
    F(V16, 0x80) = F(V16, 0x70);
    F(V16, 0x70) = F(V16, 0x1f8);
    if (o->f8 != 0) {
        func_ov000_01ffd224(o->f8);
        func_ov000_01ffd29c((u8 *)o + 0x1f8, (u8 *)o + 0x1f8);
        if (q->f4a_m == 0) func_020021a8((u8 *)o + 0x20c, o->f8 + 0x40, (u8 *)o + 0x20c);
    }
    F(V16, 0x60) = F(V16, 0x50);
    F(V16, 0x50) = F(V16, 0x1f8);
    switch (q->f4a_m) {
    case 3:
        func_02031740(&w.m38, o);
        func_020021a8((u8 *)o + 0x20c, &w.m38, (u8 *)o + 0x20c);
        break;
    case 6:
        func_02031788(&w.m38, o, (u8 *)o + 0x80, (u8 *)o + 0x70);
        func_020021a8((u8 *)o + 0x20c, &w.m38, (u8 *)o + 0x20c);
        break;
    }
    if (!q->f4b_b) func_02002018((u8 *)o + 0x20c, (u8 *)o + 0x20c, S(0x100), S(0x104), S(0x108));
    F(V16, 0x23c) = F(V16, 0x1f8);
    S(0x248) = 0x1000;
    func_0202fc14(2, o);
}
