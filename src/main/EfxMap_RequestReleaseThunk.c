#include "types.h"

extern s32 EfxMap_RequestRelease(u32 handle);

void EfxMap_RequestReleaseThunk(u32 handle)
{
    EfxMap_RequestRelease(handle);
}
