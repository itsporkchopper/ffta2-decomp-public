#include "types.h"
extern struct { u8 p[0x40]; u16 f40; u8 f42; u8 p2[5]; u8 f48; u8 f49; } gDualScreen3DRenderState;
extern void MTX_Identity44_(void *);
extern void MTX_TransApply44(void *, void *, u32, u32, u32);
void DualScreen3D_InitRenderState(void)
{
    MTX_Identity44_(&gDualScreen3DRenderState);
    MTX_TransApply44(&gDualScreen3DRenderState, &gDualScreen3DRenderState, 0, 0, 0);
    gDualScreen3DRenderState.f40 = 0x7fff;
    gDualScreen3DRenderState.f42 = 0x1f;
    gDualScreen3DRenderState.f48 = 0x10;
    gDualScreen3DRenderState.f49 = 0;
}
