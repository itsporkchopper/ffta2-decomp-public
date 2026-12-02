#include "event_script_scene_state.h"
#include "save_data.h"

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern s32 MenuGraphics_GetSceneTaskIndex(void *p);
extern void MenuGraphics_SetSceneTaskIndex(s32 sceneTaskIndex);
extern void Graphics_ConfigureDisplayLayout(s32 layoutMode);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void GraphicsHeap_Init(s32 mode);
extern void Scene_InitializeUiResources(s32 uiResourceMode);
extern void Scene_BeginSharedResourceLoads(s32 a);
extern void EventScript_ResetResourcesAndQueueProgramZero(void);
extern void EventScript_ResetSavedSceneRuntimeState(void);
extern void EventScript_LoadResourcesFromSavedSelection(s32 selectionMode);

void EventScript_InitializeSceneResources(void)
{
    if (MenuGraphics_GetSceneTaskIndex(SaveData_GetSecondaryBlockThunk()) == 0x14) {
        MenuGraphics_SetSceneTaskIndex(0xb);
    }
    Graphics_ConfigureDisplayLayout(1);
    MI_CpuFill8(&gEventScriptSceneTransitionAndResourceStateStorage, 0, 0xc);
    GraphicsHeap_Init(2);
    Scene_InitializeUiResources(2);
    Scene_BeginSharedResourceLoads(2);
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState) {
        EventScript_ResetResourcesAndQueueProgramZero();
    } else {
        EventScript_ResetSavedSceneRuntimeState();
    }
    EventScript_LoadResourcesFromSavedSelection(0);
}
