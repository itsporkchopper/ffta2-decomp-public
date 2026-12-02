#include "world_map_state.h"

typedef struct WorldMapExitTaskPrefixView {
    void *pad[3];
    void (*yieldCallback)(s32);
} WorldMapExitTaskPrefixView;

extern WorldMapState *gWorldMap;
extern void *gUiWindowSharedHelpLayoutResource;
extern void UiObj_RequestDestroy(void *);
extern void UiTexture_Release(void *);
extern void Mem_Free(void *);
extern void UiTextPanel_ReleaseGroup(void);
extern s32 UiObj_TestRegistryAbsence(s32);
extern void WorldMap_ReleaseListedEffects(void);
extern void Task_Kill(void *);
extern void EventScript_DestroyQueueTask(void);
extern void WorldMap_DestroyAreaLabel(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(void *);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void WorldMap_FadeOutAndUnloadMusic(WorldMapExitTaskPrefixView *, s32);
extern void GraphicsHeap_Shutdown(void);

void WorldMap_Exit(WorldMapExitTaskPrefixView *exitTask)
{
    s32 registryWaitStepCount, registryTargetAddress;
    UiObj_RequestDestroy(gWorldMap->mapViewWindow);
    UiObj_RequestDestroy(gWorldMap->areaTextureWindow);
    UiObj_RequestDestroy(gWorldMap->layoutBWindow);
    UiObj_RequestDestroy(gWorldMap->layoutCWindow);
    UiObj_RequestDestroy(gWorldMap->layoutDWindow);
    UiObj_RequestDestroy(gWorldMap->layoutEWindow);
    UiObj_RequestDestroy(gWorldMap->layoutFWindow);
    UiObj_RequestDestroy(gWorldMap->nodeInfoPanel);
    UiObj_RequestDestroy(gWorldMap->areaInfoPanel);
    UiObj_RequestDestroy(gWorldMap->areaViewOverlayWindow);
    UiObj_RequestDestroy(gWorldMap->menuButton);
    if (gWorldMap->airLineWindow != 0) {
        UiObj_RequestDestroy(gWorldMap->airLineWindow);
    }
    if (gWorldMap->nodeGraTexture != 0) {
        UiTexture_Release(gWorldMap->nodeGraTexture);
        gWorldMap->nodeGraTexture = 0;
    }
    if (gWorldMap->airLineTexture != 0) {
        UiTexture_Release(gWorldMap->airLineTexture);
        gWorldMap->airLineTexture = 0;
    }
    Mem_Free(gWorldMap->nodeGraPixelBuffer);
    UiTextPanel_ReleaseGroup();
    registryWaitStepCount = 1;
    registryTargetAddress = 0;
    for (;;) {
        if (UiObj_TestRegistryAbsence(registryTargetAddress) != 0) break;
        exitTask->yieldCallback(registryWaitStepCount);
    }
    WorldMap_ReleaseListedEffects();
    exitTask->yieldCallback(2);
    Task_Kill(gWorldMap->sceneUiUpdateTask);
    Task_Kill(gWorldMap->sceneUiDrawTask);
    Task_Kill(gWorldMap->deferredTransferFreeTask);
    Task_Kill(gWorldMap->sceneProjectionSetupTask);
    Task_Kill(gWorldMap->effectUpdateTask);
    Task_Kill(gWorldMap->rootTreeUpdateTask);
    Task_Kill(gWorldMap->rootTreeRenderTask);
    Task_Kill(gWorldMap->graphicsSubmitTask);
    EventScript_DestroyQueueTask();
    WorldMap_DestroyAreaLabel();
    gWorldMap->areaPanelVisibilityRequest = 0;
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gWorldMap->worldGraLayoutResource);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    SystemData_FreeTable(8);
    SystemData_FreeTable(9);
    SystemData_FreeTable(0xb);
    SystemData_FreeTable(0xa);
    Mem_Free(gWorldMap->selectPaletteData);
    Mem_Free(gWorldMap->locaPaletteData);
    Mem_Free(gWorldMap->worldBackPaletteData);
    Mem_Free(gWorldMap->worldBack2PaletteData);
    Mem_Free(gWorldMap->worldMiniData);
    Mem_Free(gWorldMap->normalPaletteData);
    Mem_Free(gWorldMap->worldPointData);
    if (gWorldMap->shipLineData != 0) {
        Mem_Free(gWorldMap->shipLineData);
    }
    WorldMap_FadeOutAndUnloadMusic(exitTask, 0x10);
    Mem_Free(gWorldMap);
    gWorldMap = 0;
    GraphicsHeap_Shutdown();
}
