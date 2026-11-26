#include "types.h"

extern void EfxSequenceResource_Release(s32);

u8 *EfxSequenceResource_ProcessReleaseCommand(u8 *p)
{
    EfxSequenceResource_Release(p[1]);
    return p + 2;
}
