#include "types.h"

typedef struct { u32 f0; u32 f4; u8 b8; u8 pad9; u16 ha; u16 hc; u8 pade[0xe]; void *f1c; } Ar;
typedef struct { u8 b0; void *f4; s32 f8; u16 hc; u8 be; u8 bf; void *f10; } E;
typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fc; s16 h10; s16 h12; u8 b14; u8 b15; u8 pad16[2];
    s32 f18; s32 f1c; u32 f20; u16 h24; u8 pad26[2]; void *o28; u8 pad2c[8];
} P;
typedef struct {
    u8 pad0[0xb0];
    s32 fb0;
    u8 pad1[4];
    s32 fb8;
    u8 pad2[0xc4];
    E e;
    E e2;
    P p;
    Ar ar;
    s32 f1fc;
    s32 f200;
    s32 f204;
    u8 b208;
    u8 pad3;
    u16 h20a;
} O;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } D;
extern D data_0211dee8;
extern void func_02009594(void *, s32, s32);
extern void func_020e5d28(O *, void *, s32);
extern void func_020e5d3c(O *, s32, s32);
extern void func_020b278c(O *, s32, s32, s32, s32);
extern void func_020b25c8(O *);
extern void func_020daa9c(void);
extern void func_020daa80(void);

#define PP ((P *)e)

void func_020db480(O *o)
{
    Ar *a = &o->ar;
    E *e;
    func_02009594(a, 0, 0x20);
    a->f0 = data_0211dee8.f18;
    a->f4 = data_0211dee8.f1c;
    a->b8 = 1;
    a->ha = o->fb8 + 0x36b0;
    a->hc = 9;
    a->f1c = o;
    o->e.b0 = 0;
    e = &o->e;
    e->f4 = func_020daa9c;
    e->f8 = 0;
    e->hc = 0;
    e->be = 0x20;
    e->bf = 0;
    e->f10 = a;
    o->f1fc = 0;
    o->f200 = 0x3f000000;
    o->f204 = 0x3f800000;
    func_02009594(&o->p, 0, 0x34);
    o->p.o28 = o;
    o->p.h24 = o->fb8 + 0xa410;
    e = (E *)&o->p;
    func_02009594(e, 0, 0x24);
    PP->f0 = 1;
    PP->f4 = 0;
    PP->f8 = 0;
    PP->fc = 0;
    PP->f18 = 0;
    PP->f1c = 1;
    PP->f20 |= 8;
    PP->h10 = 0x7fff;
    PP->h12 = 0x7fff;
    PP->f4 = 0;
    PP->f8 = 1;
    PP->f0 = 2;
    PP->b14 = 0xc8;
    PP->b15 = 0x38;
    PP->h12 = 0x6e;
    o->e2.b0 = 1;
    e = &o->e2;
    e->f4 = func_020daa80;
    e->f8 = 0;
    e->hc = 0;
    e->be = 0xff;
    e->bf = 1;
    e->f10 = &o->p;
    o->b208 = 1;
    o->h20a = o->fb8 + 0x36b0;
    func_020e5d28(o, (u8 *)o + 0xc0, 0x18);
    func_020e5d3c(o, 0xb, (s32)&o->e);
    func_020e5d3c(o, 0xe, 0x30000);
    func_020e5d3c(o, 5, 0);
    func_020e5d3c(o, 0x16, 0x20011);
    func_020e5d3c(o, 0x13, (s32)&o->f1fc);
    func_020e5d3c(o, 5, 0x1e);
    func_020e5d3c(o, 0xb, (s32)&o->e2);
    func_020e5d3c(o, 5, 0x1e);
    func_020e5d3c(o, 6, 3);
    func_020e5d3c(o, 0xc, 1);
    func_020e5d3c(o, 0xd, 1);
    func_020e5d3c(o, 0x14, 0);
    func_020e5d3c(o, 0xd, 0);
    if (o->fb0 == 0) {
        func_020e5d3c(o, 0xf, (s32)&o->b208);
        func_020e5d3c(o, 0x10, 1);
    }
    func_020b278c(o, 0, 0, 0x100, 0xc0);
    func_020b25c8(o);
}
