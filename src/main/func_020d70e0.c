#include "types.h"
typedef struct { u8 r, g, b, a; } C;
#pragma opt_propagation off
u16 func_020d70e0(C *c, s32 key)
{
    u8 kg;
    u8 g;
    u8 kb;
    u8 r;
    s32 a;
    u8 kr;
    u8 b;
    if (c == 0) {
        return 0;
    }
    if (key == 0x7fff) {
        r = c->r;
        g = c->g;
        b = c->b;
    } else {
        kr = key & 0x1f;
        kg = (key & 0x3e0) >> 5;
        kb = (key & 0x7c00) >> 10;
        r = kr * c->r / 31;
        g = kg * c->g / 31;
        b = kb * c->b / 31;
    }
    a = c->a;
    if (a == 0x1f) {
        return r | (g << 5) | (b << 10);
    }
    return (u8)(r * a / 31) | ((u8)(g * a / 31) << 5) | ((u8)(b * a / 31) << 10);
}
