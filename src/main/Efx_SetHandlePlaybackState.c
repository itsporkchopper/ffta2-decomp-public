#include "types.h"

extern void func_02025a38(u32 h, u32 b);
extern void EfxCommon_SetPlaybackState(u32 h, u32 b);

void Efx_SetHandlePlaybackState(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        func_02025a38(h, b);
        break;
    case 2:
        EfxCommon_SetPlaybackState(h, b);
        break;
    }
}
