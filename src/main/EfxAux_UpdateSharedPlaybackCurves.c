#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_UpdatePlaybackCurves(u32, u32);

void EfxAux_UpdateSharedPlaybackCurves(void)
{
    EfxAux_UpdatePlaybackCurves(gEfxAuxSharedPlaybackHeadAndResource.p8, gEfxAuxSharedPlaybackHeadAndResource.pc);
    EfxAux_UpdatePlaybackCurves(gEfxAuxSharedPlaybackHeadAndResource.p0, gEfxAuxSharedPlaybackHeadAndResource.p4);
}
