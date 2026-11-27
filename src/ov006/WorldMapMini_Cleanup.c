#include "types.h"

typedef struct WorldMapMiniTaskContext {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} WorldMapMiniTaskContext;

typedef struct WorldMapMiniCleanupStateView {
    s32 f0, f4, f8, projectionTaskId, f10, f14, systemLayoutId, mapLayoutId;
    s32 baseWindowId, areaMapWindowId;
    u8 pad28[0xfc - 0x28];
    s16 hoverTextId;
    u8 pad_fe[0x108 - 0xfe];
    s32 miniWorldDataAddress;
    u8 pad10c[4];
    s32 areaInfoWindowId;
    u8 pad114[0x118 - 0x114];
    u8 effectSlots[4][0x4c];
    u8 pad_e[0x530 - 0x118 - 4 * 0x4c];
    u8 f530[0x90];
    s32 characterRegionBackup, characterPrefixBackup, nextCharacterPrefixBackup;
} WorldMapMiniCleanupStateView;

extern WorldMapMiniCleanupStateView *gWorldMapMiniRuntimeState;
extern u16 gWorldMapMiniReturnSceneSubmode;
extern s32 gUiWindowSharedHelpLayoutResource;
extern void Auction_RunScreenFade(WorldMapMiniTaskContext *, s32);
extern void UiTextPanel_HideById(s32);
extern void Efx_RequestHandleRelease(s32);
extern void TextObject_DestroyById(s32);
extern void UiObj_RequestDestroy(s32);
extern s32 UiObj_TestRegistryAbsence(s32);
extern void UiTextPanel_ReleaseGroup(void);
extern void Task_SetPostCallback(WorldMapMiniTaskContext *, s32);
extern void Task_Kill(s32);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void WorldMapMini_ReleaseSubPalettesAndCharacters(s32);
extern void WorldMapMini_ReleaseSubBgTilemaps(s32);
extern void WorldMapMini_ReleaseSubBg0Tilemap(s32);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(s32);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void Auction_ReleaseSharedDataTables(void);
extern void Mem_Free(s32);
extern void GraphicsHeap_Shutdown(void);

#pragma opt_strength_reduction off
void WorldMapMini_Cleanup(WorldMapMiniTaskContext *task)
{
    s32 i;
    s32 windowId;
    Auction_RunScreenFade(task, 0x21);
    UiTextPanel_HideById(0x80);
    i = 0;
    goto cond;
body:
    if (*(s32 *)(gWorldMapMiniRuntimeState->effectSlots[0] + i * 0x4c) != 0) {
        Efx_RequestHandleRelease(*(s32 *)(gWorldMapMiniRuntimeState->effectSlots[0] + i * 0x4c + 4));
        *(s32 *)(gWorldMapMiniRuntimeState->effectSlots[0] + i * 0x4c) = 0;
    }
    i++;
cond:
    if (i < 4) goto body;
    if (gWorldMapMiniRuntimeState->hoverTextId != -1) TextObject_DestroyById(gWorldMapMiniRuntimeState->hoverTextId);
    UiObj_RequestDestroy(gWorldMapMiniRuntimeState->baseWindowId);
    UiObj_RequestDestroy(gWorldMapMiniRuntimeState->areaMapWindowId);
    UiObj_RequestDestroy(gWorldMapMiniRuntimeState->areaInfoWindowId);
    windowId = gWorldMapMiniRuntimeState->baseWindowId;
  w0:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w0; }
    windowId = gWorldMapMiniRuntimeState->areaMapWindowId;
  w1:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w1; }
    windowId = gWorldMapMiniRuntimeState->areaInfoWindowId;
  w2:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w2; }
    task->yieldCallback(2);
    UiTextPanel_ReleaseGroup();
    windowId = 0;
  w3:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w3; }
    Task_SetPostCallback(task, 0);
    Task_Kill(gWorldMapMiniRuntimeState->f0);
    Task_Kill(gWorldMapMiniRuntimeState->f4);
    Task_Kill(gWorldMapMiniRuntimeState->f8);
    Task_Kill(gWorldMapMiniRuntimeState->projectionTaskId);
    Task_Kill(gWorldMapMiniRuntimeState->f10);
    Task_Kill(gWorldMapMiniRuntimeState->f14);
    switch (gWorldMapMiniReturnSceneSubmode) {
    case 2:
        SubOam_ClearRange(0, -1);
        MenuGraphics_QueueSubOam();
        MenuGraphics_ReleaseSprites(gWorldMapMiniRuntimeState->f530, 1);
        WorldMapMini_ReleaseSubPalettesAndCharacters(0);
        WorldMapMini_ReleaseSubBgTilemaps(0);
        WorldMapMini_ReleaseSubBg0Tilemap(0);
        break;
    case 6:
        break;
    }
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiResource_FreeLoadedData(gWorldMapMiniRuntimeState->systemLayoutId);
    UiResource_FreeLoadedData(gWorldMapMiniRuntimeState->mapLayoutId);
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    Auction_ReleaseSharedDataTables();
    if (gWorldMapMiniRuntimeState->characterRegionBackup != 0) Mem_Free(gWorldMapMiniRuntimeState->characterRegionBackup);
    if (gWorldMapMiniRuntimeState->characterPrefixBackup != 0) Mem_Free(gWorldMapMiniRuntimeState->characterPrefixBackup);
    if (gWorldMapMiniRuntimeState->nextCharacterPrefixBackup != 0) Mem_Free(gWorldMapMiniRuntimeState->nextCharacterPrefixBackup);
    Mem_Free(gWorldMapMiniRuntimeState->miniWorldDataAddress);
    Mem_Free((s32)gWorldMapMiniRuntimeState);
    gWorldMapMiniRuntimeState = 0;
    GraphicsHeap_Shutdown();
}
#pragma opt_strength_reduction reset
