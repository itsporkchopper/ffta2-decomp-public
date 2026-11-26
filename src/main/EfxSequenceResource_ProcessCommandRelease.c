#include "types.h"

extern void EfxSequenceResource_ReleaseCommand(s32, s32);

u8 *EfxSequenceResource_ProcessCommandRelease(u8 *p)
{
    EfxSequenceResource_ReleaseCommand(p[1], p[2]);
    return p + 3;
}
