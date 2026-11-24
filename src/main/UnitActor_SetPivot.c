#include "types.h"

typedef struct {
    u8 pad[0x54];
    u8 f54;
    u8 f55;
    u8 pad2[0xf4 - 0x56];
    u8 f4;
} O;

void UnitActor_SetPivot(O *o, u32 a, u32 b)
{
    if (!(o->f4 & 0x20)) {
        o->f54 = a;
        o->f55 = b;
    }
}
