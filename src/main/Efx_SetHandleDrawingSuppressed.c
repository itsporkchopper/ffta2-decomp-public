#include "types.h"

extern void EfxPool_SetDrawingSuppressed(u32 h, u32 b);
extern void EfxCommon_SetDrawingSuppressed(u32 h, u32 b);

void Efx_SetHandleDrawingSuppressed(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        EfxPool_SetDrawingSuppressed(h, b);
        break;
    case 2:
        EfxCommon_SetDrawingSuppressed(h, b);
        break;
    }
}
