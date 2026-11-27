#include "types.h"

typedef struct O {
    u8 p0[0x80];
    u16 h80, h82, h84;
    u8 a : 1;
    u8 b : 1;
    u8 pad87;
    u32 f88;
    u8 p8c[0x4e];
    u16 hda_0 : 1;
    u16 hda_1 : 1;
} O;

u32 UnitActor_DetachMovementPath(O *o)
{
    u32 r = o->f88;
    o->a = 0;
    o->hda_1 = 0;
    o->b = 0;
    o->f88 = 0;
    return r;
}
