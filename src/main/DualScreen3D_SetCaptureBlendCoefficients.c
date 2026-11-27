#include "types.h"
extern struct { u8 p[0x48]; u8 f48; u8 f49; } gDualScreen3DRenderState;
void DualScreen3D_SetCaptureBlendCoefficients(u32 a, u32 b)
{
    if (a > 0x10) a = 0x10;
    if (b > 0x10) b = 0x10;
    gDualScreen3DRenderState.f48 = a;
    gDualScreen3DRenderState.f49 = b;
}
