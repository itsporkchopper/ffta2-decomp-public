#include "types.h"

extern void EfxPool_SetPlaybackState(u32 h, u32 b);
extern void EfxCommon_SetPlaybackState(u32 h, u32 b);

void Efx_SetHandlePlaybackState(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        EfxPool_SetPlaybackState(h, b);
        break;
    case 2:
        EfxCommon_SetPlaybackState(h, b);
        break;
    }
}
