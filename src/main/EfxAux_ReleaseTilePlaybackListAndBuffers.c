#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; void *pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 data_02127d04[];
extern void EfxAux_FreePlaybackBuffers(void *);
extern void DList_FreeAllNodes(u8 *);

void EfxAux_ReleaseTilePlaybackListAndBuffers(void)
{
    EfxAux_FreePlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.pc);
    DList_FreeAllNodes(data_02127d04);
}
