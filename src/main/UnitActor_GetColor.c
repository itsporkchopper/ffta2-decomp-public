#include "types.h"

typedef struct {
    u8 pad[0x60];
    u16 f60;
    u8 pad2[0xf4 - 0x62];
    u8 f4;
} O;

u16 UnitActor_GetColor(O *o)
{
    if (o->f4 & 8) {
        return 0x7fff;
    }
    return o->f60;
}
