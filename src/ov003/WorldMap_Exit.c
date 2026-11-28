#include "types.h"

typedef struct WorldMapExitResourcePrefixView {
    u8 pad0[0xc0];
    void *selectPaletteData;
    void *normalPaletteData;
    void *locaPaletteData;
    void *worldBackPaletteData;
    void *worldBack2PaletteData;
    void *worldMiniData;
    void *worldPointData;
    u8 paddc[0x8];
    void *shipLineData;
    void *airLineTexture;
    u8 padec[0x58];
    void *mapViewWindow;
    void *areaTextureWindow;
    void *f14c;
    void *f150;
    void *f154;
    void *f158;
    void *f15c;
    u8 pad160[0x4];
    void *nodeInfoPanel;
    void *areaInfoPanel;
    void *areaViewOverlayWindow;
    void *airLineWindow;
    void *menuButton;
    u8 pad178[0x14];
    void *worldGraLayoutResource;
    void *sceneUiUpdateTask;
    void *sceneUiDrawTask;
    void *deferredTransferFreeTask;
    void *sceneProjectionSetupTask;
    void *effectUpdateTask;
    void *rootTreeUpdateTask;
    void *rootTreeRenderTask;
    void *graphicsSubmitTask;
    u8 pad1b0[0x81bc];
    void *nodeGraTexture;
    void *nodeGraPixelBuffer;
    u8 pad8374[0x8393-0x8374];
    u8 areaPanelVisibilityRequest;
} WorldMapExitResourcePrefixView;
typedef struct WorldMapExitTaskPrefixView {
    void *pad[3];
    void (*yieldCallback)(s32);
} WorldMapExitTaskPrefixView;

extern WorldMapExitResourcePrefixView *gWorldMap;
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
extern void SystemData_FreeTable(s32);
extern void WorldMap_FadeOutAndUnloadMusic(WorldMapExitTaskPrefixView *, s32);
extern void GraphicsHeap_Shutdown(void);

void WorldMap_Exit(WorldMapExitTaskPrefixView *exitTask)
{
    s32 registryWaitStepCount, registryTargetAddress;
    UiObj_RequestDestroy(gWorldMap->mapViewWindow);
    UiObj_RequestDestroy(gWorldMap->areaTextureWindow);
    UiObj_RequestDestroy(gWorldMap->f14c);
    UiObj_RequestDestroy(gWorldMap->f150);
    UiObj_RequestDestroy(gWorldMap->f154);
    UiObj_RequestDestroy(gWorldMap->f158);
    UiObj_RequestDestroy(gWorldMap->f15c);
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
