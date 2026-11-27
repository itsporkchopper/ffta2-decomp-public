#include "types.h"

typedef struct { u32 pad : 9; s32 f : 1; } B;

extern s32 EventScript_GetTransitionResourceEntryId(void);
extern void *SaveData_GetSecondaryBlockThunk(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32 a);
extern void Scene_StopRuntimeTasks(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern void Scene_ReleaseLoadedUiResources(void);
extern void GraphicsHeap_Shutdown(void);

void EventScript_ReleaseSceneResources(void)
{
    if (EventScript_GetTransitionResourceEntryId() == 0) {
        s32 v;
        switch (((B *)SaveData_GetSecondaryBlockThunk())->f) {
        default:
            v = 0;
            break;
        case 0:
            v = 1;
        }
        EventScript_ReleaseResourcesAndResetSelection(v);
    }
    Scene_StopRuntimeTasks();
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    ResourceLoad_ReleaseEntryDataPair();
    Scene_ReleaseLoadedUiResources();
    GraphicsHeap_Shutdown();
}
