#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } gDualScreen3D;
extern s32 Efx_GetHandleStatus(u32);
BOOL DualScreen3D_PollEffectFinished(void)
{
    if (gDualScreen3D.f8 == 0) return 0;
    if (Efx_GetHandleStatus(gDualScreen3D.f8) != 5) return 0;
    gDualScreen3D.f8 = 0;
    return 1;
}
