#include "types.h"

typedef struct {
    u8 pad[0x10];
    u32 a;
    u32 b;
    u32 c;
} O;

u16 UnitActor_NextRandomU16(O *o)
{
    u32 s = o->c + o->b * o->a;
    o->a = s;
    return s >> 16;
}
