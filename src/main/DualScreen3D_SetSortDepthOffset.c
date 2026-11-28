#include "types.h"
extern struct { u8 p[0x44]; u32 f44; } gDualScreen3DRenderState;
void DualScreen3D_SetSortDepthOffset(u32 sortDepthOffset)
{
    gDualScreen3DRenderState.f44 = sortDepthOffset;
}
