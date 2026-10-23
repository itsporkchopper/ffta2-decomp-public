#include "types.h"

typedef struct {
    u8 pad[0xda];
    u16 da;
} O;

BOOL func_0205eb20(O *o)
{
    return (o->da & 0x10) != 0;
}
