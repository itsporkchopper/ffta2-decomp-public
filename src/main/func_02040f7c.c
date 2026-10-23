#include "types.h"

typedef struct { s32 x, y, z, w; } V;

typedef struct {
    u8 pad[0x14];
    u32 f14;
} Q;

typedef struct {
    u8 pad[0x49];
    u8 : 2;
    u8 b2 : 1;
    u8 b3 : 1;
} Fl;

typedef struct {
    u8 pad0[0x152 - 0x0];
    u8 f152;
    u8 pad1[0x154 - 0x153];
    u8 *f154;
    Q *f158;
} P;

typedef struct {
    u8 pad[0x8];
    u32 f8;
    u8 padc[4];
    P *f10;
} S;

typedef struct {
    u32 w;
    V c;
    V b;
    V a;
} L;

extern void func_ov000_01fff130(V *out, void *k, s32 n);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe9b4(void *a, void *b);
extern void func_ov000_01ffd224(u32 a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern s32 func_ov000_01ffed38(void *a, s32 n);
extern u32 func_ov000_01fff668(void *a, s32 n);
extern void func_ov000_01ffeb28(void *a, void *b, void *c);
extern void func_02040d84(u8 *a, void *b);
extern void func_0202fc14(s32 a, void *b, u32 c);

void func_02040f7c(S *o)
{
    P *p;
    L l;
    u8 *ob = (u8 *)o;
    p = o->f10;
    func_ov000_01fff130(&l.a, (u8 *)p + 0x94, *(s32 *)(ob + 0x28));
    *(V *)(ob + 0x1f8) = l.a;
    func_ov000_01ffe94c(ob + 0x1f8, ob + 0x40);
    if (o->f8 != 0) {
        func_ov000_01ffd224(o->f8);
        func_ov000_01ffd29c(ob + 0x1f8, ob + 0x1f8);
    }
    *(V *)(ob + 0x60) = *(V *)(ob + 0x50);
    *(V *)(ob + 0x50) = *(V *)(ob + 0x1f8);
    func_ov000_01fff130(&l.b, (u8 *)p + 0xc8, *(s32 *)(ob + 0x28));
    *(V *)(ob + 0xf0) = l.b;
    if (((Fl *)p)->b3) {
        func_ov000_01ffe94c(ob + 0xf0, ob + 0xc0);
    }
    func_ov000_01fff130(&l.c, (u8 *)p + 0xfc, *(s32 *)(ob + 0x28));
    *(V *)(ob + 0x100) = l.c;
    if (((Fl *)p)->b2) {
        func_ov000_01ffe9b4(ob + 0x100, ob + 0xe0);
    }
    {
        s32 x = func_ov000_01ffed38((u8 *)p + 0x130, *(s32 *)(ob + 0x28));
        *(s32 *)(ob + 0x210) = x;
        if (x < 0) {
            *(s32 *)(ob + 0x210) = 0;
        } else if (x > 0x10) {
            *(s32 *)(ob + 0x210) = 0x10;
        }
    }
    {
        s32 x = func_ov000_01ffed38((u8 *)p + 0x140, *(s32 *)(ob + 0x28));
        *(s32 *)(ob + 0x214) = x;
        if (x < 0) {
            *(s32 *)(ob + 0x214) = 0;
        } else if (x > 0x10) {
            *(s32 *)(ob + 0x214) = 0x10;
        }
    }
    {
        u32 r = func_ov000_01fff668((u8 *)p + 0x50, *(s32 *)(ob + 0x28));
        u32 k;
        *(u32 *)(ob + 0x1d4) = r;
        k = *(u32 *)(ob + 0x1d0);
        l.w = r;
        if (k != 0x10101010) {
        func_ov000_01ffeb28(ob + 0x1d4, ob + 0x1d4, ob + 0x1d0);
    }
    }
    func_02040d84(p->f154, ob + 0x1d4);
    *(u32 *)(ob + 0x208) = p->f158->f14 + (p->f152 - 1) * 8;
    func_0202fc14(2, o, *(u32 *)(ob + 0x208));
}
