#include "types.h"

typedef struct I {
    u32 f0;
    u32 f4;
    u32 f8;
    s16 fc;
    s16 fe;
    s16 f10;
    s16 f12;
    u8 pad14[4];
    u32 f18;
} I;

typedef struct O {
    u8 pad0[0x7c];
    void *f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u8 pad8c[8];
    s16 f94;
    s16 f96;
    u8 pad98[4];
    s16 f9c;
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
    u8 padaa[10];
    s16 fb4;
    s16 fb6;
    u8 fb8;
    u8 fb9;
    u8 fba;
    u8 fbb;
    u16 fbc;
    u8 padbe[6];
    u32 fc4_0 : 4;
    u32 fc4_4 : 1;
    u32 fc4_5 : 1;
    u32 fc4_6 : 1;
    u32 fc4_7 : 1;
    u32 fc8;
} O;

extern O *func_020b1cfc(void *p, s32 size, void *fn, s32 z);
extern void func_020b20d0(O *o, void *c);
extern void func_020b37c4(O *o, s32 a, s32 b, s32 c);
extern s32 func_020b31e8();
extern s32 func_020b3490();

O *func_020b3684(I *i)
{
    O *o;
    void *c;
    s32 fe;
    o = func_020b1cfc(0, 0xcc, func_020b31e8, 0);
    o->f7c = func_020b1cfc(0, 0x7c, func_020b3490, 0);
    c = o->f7c;
    o->f84 = i->f4;
    o->f88 = i->f8;
    o->f80 = i->f0;
    o->fa8 = 0;
    o->fa2 = 0;
    o->fa6 = 0;
    o->fa4 = 0;
    o->f94 = i->f10;
    o->f96 = i->f12;
    o->f9e = i->fc;
    fe = i->fe;
    o->f9c = fe;
    o->fa0 = o->f9e * fe;
    o->fc8 = i->f18;
    o->fb4 = 1;
    o->fb6 = 2;
    o->fb9 = 1;
    o->fb8 = 4;
    o->fba = 0xa;
    o->fbb = 8;
    o->fc4_4 = 1;
    o->fc4_5 = 1;
    o->fc4_6 = 0;
    o->fbc = 0xffff;
    func_020b20d0(o, c);
    func_020b37c4(o, o->f9e, o->fa0, 1);
    return o;
}
