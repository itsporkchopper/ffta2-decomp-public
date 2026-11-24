#include "types.h"

extern u32 DualScreen3D_GetEffectStatus(u32 h);
extern u32 EfxPool_GetHandleStatus(u32 h);
extern u32 EfxCommon_GetHandleStatus(u32 h);
extern u32 EfxMap_GetHandleStatus(u32 h);

u32 Efx_GetHandleStatus(u32 h)
{
    if (h == 0xffffffff) {
        return DualScreen3D_GetEffectStatus(h);
    }
    switch ((h >> 28) & 0xf) {
    case 1:
        return EfxPool_GetHandleStatus(h);
    case 2:
        return EfxCommon_GetHandleStatus(h);
    case 3:
        return EfxMap_GetHandleStatus(h);
    default:
        return 0;
    }
}
