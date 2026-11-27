#include "types.h"
extern void Efx_SetHandlePlaybackState(u32, u32);
extern void Efx_SetHandleDrawingSuppressed(u32, u32);
void EfxCommon_SetHandlePlaybackAndDrawingEnabled(u32 a, u32 b)
{
    if (b != 0) {
        Efx_SetHandlePlaybackState(a, 1);
        Efx_SetHandleDrawingSuppressed(a, 0);
    } else {
        Efx_SetHandlePlaybackState(a, 0);
        Efx_SetHandleDrawingSuppressed(a, 1);
    }
}
