#include "types.h"

typedef struct {
    u8 pad[0xda];
    u16 da;
} O;

BOOL func_0205ec1c(O *o)
{
    return (o->da & 8) == 0;
}
