#include "types.h"

extern struct { u32 p0; void *p4; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gAudioStreamThreadStackTop[];
extern void EfxAux_FreePlaybackBuffers(void *);
extern void DList_FreeAllNodes(u8 *);

void EfxAux_FreeSharedPlaybackBuffersAndNodes(void)
{
    EfxAux_FreePlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.p4);
    DList_FreeAllNodes(gAudioStreamThreadStackTop + 4);
}
