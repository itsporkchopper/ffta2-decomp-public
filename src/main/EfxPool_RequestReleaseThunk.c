#include "types.h"

extern u32 EfxPool_RequestRelease(u32);

u32 EfxPool_RequestReleaseThunk(u32 h)
{
    return EfxPool_RequestRelease(h);
}
