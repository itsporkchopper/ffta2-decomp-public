#include "types.h"
extern struct { u8 p[0x40]; u16 f40; u8 f42; } gDualScreen3DRenderState;
void DualScreen3D_SetColorAndAlpha(u32 r, u32 g, u32 b, u32 a)
{
    if (r > 0x1f) r = 0x1f;
    if (g > 0x1f) g = 0x1f;
    if (b > 0x1f) b = 0x1f;
    gDualScreen3DRenderState.f40 = r | (g << 5) | (b << 10);
    if (a < 1) a = 1;
    else if (a > 0x1f) a = 0x1f;
    gDualScreen3DRenderState.f42 = a;
}
