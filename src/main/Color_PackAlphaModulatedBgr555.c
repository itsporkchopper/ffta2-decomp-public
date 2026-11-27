#include "types.h"
typedef struct { u8 r, g, b, a; } C;
u16 Color_PackAlphaModulatedBgr555(C *c)
{
    s32 a;
    if (c == 0) {
        return 0;
    }
    a = c->a;
    if (a == 0x1f) {
        return c->r | (c->g << 5) | (c->b << 10);
    }
    return (u8)(c->r * a / 31) | ((u8)(c->g * a / 31) << 5) | ((u8)(c->b * a / 31) << 10);
}
