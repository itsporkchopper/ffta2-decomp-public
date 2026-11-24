#include "types.h"

extern u32 EfxPool_StartSequence(u32 h, u32 b);
extern u32 EfxCommon_StartSequence(u32 h, u32 b);
extern u32 EfxMap_StartSequence(u32 h, u32 b);

u32 Efx_StartHandleSequence(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        return EfxPool_StartSequence(h, b);
    case 2:
        return EfxCommon_StartSequence(h, b);
    case 3:
        return EfxMap_StartSequence(h, b);
    default:
        return 0;
    }
}
