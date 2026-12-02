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
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
extern void Mem_SetAllocMode(u32);
extern void Efx_SetTextureResourceHeapId(u32);
extern void EfxCommon_LoadDefaultResources(void);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern void EfxCommon_LoadWorldMapResources(void);
extern void EfxCommon_LoadAuctionResources(void);
extern void EfxCommon_LoadTitleResources(void);

void EfxCommon_InitForScene(void)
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
    if (Scene_GetCurrentId() == 2 && Scene_GetSubmode() != 2 && Scene_GetSubmode() != 3
        && Scene_GetSubmode() != 4 && Scene_GetSubmode() != 5 && Scene_GetSubmode() != 6
        && Scene_GetSubmode() != 7 && Scene_GetSubmode() != 8) {
        Mem_SetAllocMode(2);
        Efx_SetTextureResourceHeapId(0);
        EfxCommon_LoadDefaultResources();
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return;
    }
    if (Scene_GetCurrentId() == 4 || Scene_GetCurrentId() == 6) {
        Mem_SetAllocMode(3);
        EfxCommon_LoadWorldMapResources();
        Mem_ResetAllocMode();
    } else if (Scene_GetCurrentId() == 5) {
        Mem_SetAllocMode(3);
        EfxCommon_LoadAuctionResources();
        Mem_ResetAllocMode();
    } else if (Scene_GetCurrentId() == 9) {
        Mem_SetAllocMode(2);
        Efx_SetTextureResourceHeapId(0);
        EfxCommon_LoadTitleResources();
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
    }
}
