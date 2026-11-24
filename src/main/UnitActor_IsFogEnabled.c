#include "types.h"

typedef struct {
    u8 pad[0xda];
    u16 da;
} O;

BOOL UnitActor_IsFogEnabled(O *o)
{
    return (o->da & 0x10) != 0;
}
