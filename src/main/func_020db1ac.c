#include "types.h"

typedef struct { u32 f0; u32 f4; u8 b8; u8 pad9; u16 ha; u16 hc; u8 pade[0xe]; void *f1c; } Ar;
typedef struct { u8 b0; void *f4; s32 f8; u16 hc; u8 be; u8 bf; Ar *f10; } E;
typedef struct {
    u8 pad[0xb4];
    u8 pad2[0xc8];
    E e;
    Ar ar;
    s32 f1b0;
    s32 f1b4;
    s32 f1b8;
    u8 b1bc;
    u8 pad3;
    u16 h1be;
} O;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } D;
extern D data_0211dee8;
extern void func_02009594(void *, s32, s32);
extern void func_020e5d28(O *, void *, s32);
extern void func_020e5d3c(O *, s32, s32);
extern void func_020b278c(O *, s32, s32, s32, s32);
extern void func_020b25c8(O *);
extern void func_020daa9c(void);

void func_020db1ac(O *o)
{
    Ar *a = &o->ar;
    E *e;
    func_02009594(a, 0, 0x20);
    a->f0 = data_0211dee8.f10;
    a->f4 = data_0211dee8.f14;
    a->b8 = 1;
    a->ha = 0xfffe;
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
    o->f1b0 = 0;
    o->f1b4 = 0x3f000000;
    o->f1b8 = 0x3f800000;
    o->b1bc = 0;
    o->h1be = 0xfffe;
    func_020e5d28(o, (u8 *)o + 0xbc, 0x18);
    func_020e5d3c(o, 0xb, (s32)&o->e);
    func_020e5d3c(o, 0xe, 0x30000);
    func_020e5d3c(o, 5, 0);
    func_020e5d3c(o, 0x16, 0x2000f);
    func_020e5d3c(o, 0x13, (s32)&o->f1b0);
    func_020e5d3c(o, 5, 0x1e);
    func_020e5d3c(o, 6, 3);
    func_020e5d3c(o, 0x14, 0);
    func_020e5d3c(o, 0xd, 0);
    func_020e5d3c(o, 0xf, (s32)&o->b1bc);
    func_020e5d3c(o, 0x10, 0);
    func_020b278c(o, 0, 0, 0x100, 0xc0);
    func_020b25c8(o);
}
