#include "save_data.h"

extern s32 EventScript_GetTransitionResourceEntryId(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32 clearSavedSelection);
extern void Scene_StopRuntimeTasks(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern void Scene_ReleaseLoadedUiResources(void);
extern void GraphicsHeap_Shutdown(void);

void EventScript_ReleaseSceneResources(void)
{
    if (EventScript_GetTransitionResourceEntryId() == 0) {
        s32 clearSavedSelection;
        switch (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState) {
        default:
            clearSavedSelection = 0;
            break;
        case 0:
            clearSavedSelection = 1;
        }
        EventScript_ReleaseResourcesAndResetSelection(clearSavedSelection);
    }
    Scene_StopRuntimeTasks();
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    ResourceLoad_ReleaseEntryDataPair();
    Scene_ReleaseLoadedUiResources();
    GraphicsHeap_Shutdown();
}
