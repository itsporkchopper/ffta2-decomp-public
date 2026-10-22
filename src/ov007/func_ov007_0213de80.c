#include "types.h"
typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} O;
s32 func_ov007_0213de80(O *o)
{
    if (o != 0) { return o->b3; }
    return 1;
}
