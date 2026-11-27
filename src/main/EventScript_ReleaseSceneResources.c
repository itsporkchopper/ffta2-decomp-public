#include "types.h"

typedef struct { u32 pad : 9; s32 f : 1; } B;

extern s32 EventScript_GetTransitionResourceEntryId(void);
extern void *func_020bca7c(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32 a);
extern void Scene_StopRuntimeTasks(void);
extern void func_02026e88(void);
extern void Scene_ReleaseUiResources(void);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern void Scene_ReleaseLoadedUiResources(void);
extern void GraphicsHeap_Shutdown(void);

void EventScript_ReleaseSceneResources(void)
{
    if (EventScript_GetTransitionResourceEntryId() == 0) {
        s32 v;
        switch (((B *)func_020bca7c())->f) {
        default:
            v = 0;
            break;
        case 0:
            v = 1;
        }
        EventScript_ReleaseResourcesAndResetSelection(v);
    }
    Scene_StopRuntimeTasks();
    func_02026e88();
    Scene_ReleaseUiResources();
    ResourceLoad_ReleaseEntryDataPair();
    Scene_ReleaseLoadedUiResources();
    GraphicsHeap_Shutdown();
}
