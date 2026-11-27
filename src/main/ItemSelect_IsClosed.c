#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
} O;

s32 ItemSelect_IsClosed(O *o)
{
    if (o != 0) return o->f3;
    return 1;
}
