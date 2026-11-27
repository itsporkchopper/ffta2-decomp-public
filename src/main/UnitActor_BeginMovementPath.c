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

void UnitActor_BeginMovementPath(O *o, u16 v, u32 p, s32 c)
{
    o->h82 = v;
    o->h80 = 0;
    o->h84 = 0;
    o->f88 = p;
    o->a = 0;
    o->hda_1 = 1;
    o->b = 0;
    if (c != 0) o->b = 1;
}
