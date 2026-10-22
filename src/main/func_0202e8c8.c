#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u8 f0c;
    u8 f0d;
    u8 f0e;
    u8 f0f;
    u32 f10;
    u16 f14;
    u16 f16;
    u32 f18, f1c, f20, f24, f28;
    u8 pad2c[0xec - 0x2c];
    u32 fec;
    u32 pad_f0;
    u32 ff4, ff8, ffc;
    u32 pad100;
    u32 f104;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 f109;
    u8 pad10a;
    u8 f10b;
    u8 pad10c[0x12c - 0x10c];
    u32 f12c, f130, f134;
} O;

extern void func_02030454(u32);

void func_0202e8c8(O *o, u8 v)
{
    if (o->ff4 != 0) func_02030454(o->ff4);
    o->f0c = 0;
    o->f0d = v;
    o->f10 = 0;
    o->f0e = 0;
    o->f0f = 0;
    o->f14 = 0;
    o->f16 = 0;
    o->f18 = 0;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->fec = 0;
    o->ff4 = 0;
    o->ff8 = 0;
    o->ffc = 0;
    o->f104 = 0;
    o->b0 = 1;
    o->b1 = 1;
    o->b2 = 0;
    o->f109 = 0;
    o->f10b = 0;
    o->f12c = 0;
    o->f130 = 0x1000;
    o->f134 = 0;
}
