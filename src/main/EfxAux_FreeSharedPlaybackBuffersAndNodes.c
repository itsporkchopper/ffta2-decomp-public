#include "types.h"

extern struct { u32 p0; void *p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 data_02127cf8[];
extern void EfxAux_FreePlaybackBuffers(void *);
extern void DList_FreeAllNodes(u8 *);

void EfxAux_FreeSharedPlaybackBuffersAndNodes(void)
{
    EfxAux_FreePlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.p4);
    DList_FreeAllNodes(data_02127cf8 + 4);
}
