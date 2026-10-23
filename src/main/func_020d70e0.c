#include "types.h"
typedef struct { u8 r, g, b, a; } C;
u16 func_020d70e0(C *c, u32 key)
{
    s32 r, g, b;
    s32 a;
    if (c == 0) {
        return 0;
    }
    if (key == 0x7fff) {
        r = c->r;
        g = c->g;
        b = c->b;
    } else {
        s32 kr = key & 0x1f;
        s32 kg = (key & 0x3e0) >> 5;
        s32 kb = (key & 0x7c00) >> 10;
        r = (u8)(kr * c->r / 31);
        g = (u8)(kg * c->g / 31);
        b = (u8)(kb * c->b / 31);
    }
    a = c->a;
    if (a == 0x1f) {
        return r | (g << 5) | (b << 10);
    }
    return (u8)(r * a / 31) | ((u8)(g * a / 31) << 5) | ((u8)(b * a / 31) << 10);
}
