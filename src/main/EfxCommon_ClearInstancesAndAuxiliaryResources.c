#include "types.h"

#pragma opt_strength_reduction off
typedef struct {
    s32 handle;
    s32 pad;
    s32 instanceAddress;
    s32 pad2;
} EfxCommonHandleEntryView;

extern s32 gEfxScenePlaybackGateAndAuxAlphaStorage;
extern u8 gEfxAuxTilePlaybackHeadAndResource[];
extern u8 gEfxAuxSharedPlaybackHeadAndResource[];
extern struct {
    EfxCommonHandleEntryView handleEntries[32];
    s32 handleCounter;
} gEfxCommonFirstHandleKey;

extern void DList_FreeAllNodes(void *);
extern void Efx_ReleaseInstancesByType(u32);
extern void EfxCommon_ReleaseAuxiliaryResources(void);

void EfxCommon_ClearInstancesAndAuxiliaryResources(void)
{
    s32 i;
    EfxCommonHandleEntryView *p;

    gEfxScenePlaybackGateAndAuxAlphaStorage = 1;
    DList_FreeAllNodes(gEfxAuxTilePlaybackHeadAndResource);
    DList_FreeAllNodes(gEfxAuxSharedPlaybackHeadAndResource);
    i = 0;
    goto cond;
body:
    p = &gEfxCommonFirstHandleKey.handleEntries[i];
    p->handle = 0;
    p->instanceAddress = 0;
    i++;
cond:
    if (i < 32) goto body;
    gEfxCommonFirstHandleKey.handleCounter = 0;
    Efx_ReleaseInstancesByType(2);
    EfxCommon_ReleaseAuxiliaryResources();
}
