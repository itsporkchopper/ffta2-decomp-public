#include "types.h"

#pragma opt_strength_reduction off
typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

extern s32 gEfxScenePlaybackGateAndAuxAlphaStorage;
extern u8 gEfxAuxTilePlaybackHeadAndResource[];
extern u8 gEfxAuxSharedPlaybackHeadAndResource[];
extern struct {
    E e[32];
    s32 n;
} gEfxCommonFirstHandleKey;

extern void DList_FreeAllNodes(void *);
extern void Efx_ReleaseInstancesByType(u32);
extern void EfxCommon_ReleaseAuxiliaryResources(void);

void EfxCommon_ClearInstancesAndAuxiliaryResources(void)
{
    s32 i;
    E *p;

    gEfxScenePlaybackGateAndAuxAlphaStorage = 1;
    DList_FreeAllNodes(gEfxAuxTilePlaybackHeadAndResource);
    DList_FreeAllNodes(gEfxAuxSharedPlaybackHeadAndResource);
    i = 0;
    goto cond;
body:
    p = &gEfxCommonFirstHandleKey.e[i];
    p->a = 0;
    p->b = 0;
    i++;
cond:
    if (i < 32) goto body;
    gEfxCommonFirstHandleKey.n = 0;
    Efx_ReleaseInstancesByType(2);
    EfxCommon_ReleaseAuxiliaryResources();
}
