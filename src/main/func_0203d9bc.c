#include "types.h"
typedef struct { u8 pad[0x5fac]; s32 f5fac; } C;
extern s32 func_02049300(s32 h);
s32 func_0203d9bc(C *c)
{
    if (c->f5fac == 0) return -1;
    return func_02049300(c->f5fac);
}
