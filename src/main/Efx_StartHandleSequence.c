#include "types.h"

extern u32 EfxPool_StartSequence(u32 handle, u32 sequenceSelector);
extern u32 EfxCommon_StartSequence(u32 key, u32 n);
extern u32 EfxMap_StartSequence(u32 handle, u32 sequenceSelector);

u32 Efx_StartHandleSequence(u32 handle, u32 selector)
{
    switch ((handle >> 28) & 0xf) {
    case 1:
        return EfxPool_StartSequence(handle, selector);
    case 2:
        return EfxCommon_StartSequence(handle, selector);
    case 3:
        return EfxMap_StartSequence(handle, selector);
    default:
        return 0;
    }
}
