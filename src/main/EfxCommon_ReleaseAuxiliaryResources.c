#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern void EfxAux_ClearResource(u32);
extern void Mem_FreeAny(u32);

void EfxCommon_ReleaseAuxiliaryResources(void)
{
    if (gEfxAuxSharedPlaybackHeadAndResource.pc != 0) {
        EfxAux_ClearResource(gEfxAuxSharedPlaybackHeadAndResource.pc);
        Mem_FreeAny(gEfxAuxSharedPlaybackHeadAndResource.pc);
        gEfxAuxSharedPlaybackHeadAndResource.pc = 0;
    }
    if (gEfxAuxSharedPlaybackHeadAndResource.p4 == 0) return;
    EfxAux_ClearResource(gEfxAuxSharedPlaybackHeadAndResource.p4);
    Mem_FreeAny(gEfxAuxSharedPlaybackHeadAndResource.p4);
    gEfxAuxSharedPlaybackHeadAndResource.p4 = 0;
}
