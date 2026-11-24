#include "types.h"

extern void EfxSequenceResource_ReleaseCommand(s32, s32);

u8 *func_02038c8c(u8 *p)
{
    EfxSequenceResource_ReleaseCommand(p[1], p[2]);
    return p + 3;
}
