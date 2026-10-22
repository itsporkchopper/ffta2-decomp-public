#include "types.h"
typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
} O;
s32 func_ov007_0213dc8c(O *o)
{
    if (o != 0) { return o->b0; }
    return 1;
}
