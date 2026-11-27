#include "types.h"
typedef struct { u8 r, g, b, a; } C;
#pragma opt_propagation off
u16 Color_ModulateBgr555WithRgba(C *c, s32 key)
{
    u8 kg;
    u8 kb;
    s32 a;
    u8 kr;
    u8 r;
    u8 g;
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
    r = r * a / 31;
    g = g * a / 31;
    b = b * a / 31;
    return r | (g << 5) | (b << 10);
}
