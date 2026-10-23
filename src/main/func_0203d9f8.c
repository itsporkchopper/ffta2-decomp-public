#include "types.h"
typedef struct { u8 pad[0x5fb0]; s32 f5fb0; } C;
extern s32 func_02049300(s32 h);
s32 func_0203d9f8(C *c)
{
    if (c->f5fb0 == 0) return -1;
    return func_02049300(c->f5fb0);
}
