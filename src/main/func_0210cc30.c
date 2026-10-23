#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
} O;

s32 func_0210cc30(O *o)
{
    if (o != 0) return o->f0;
    return 1;
}
