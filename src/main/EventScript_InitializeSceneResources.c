#include "types.h"

typedef struct { u32 pad : 9; s32 f : 1; } B;

extern u8 gEventScriptSceneTransitionAndResourceStateStorage[];
extern void *SaveData_GetSecondaryBlockThunk(void);
extern s32 MenuGraphics_GetSceneTaskIndex(void *p);
extern void MenuGraphics_SetSceneTaskIndex(s32 a);
extern void Graphics_ConfigureDisplayLayout(s32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void GraphicsHeap_Init(s32 a);
extern void Scene_InitializeUiResources(s32 a);
extern void Scene_BeginSharedResourceLoads(s32 a);
extern void EventScript_ResetResourcesAndQueueProgramZero(void);
extern void EventScript_ResetSavedSceneRuntimeState(void);
extern void EventScript_LoadResourcesFromSavedSelection(s32 a);

void EventScript_InitializeSceneResources(void)
{
    if (MenuGraphics_GetSceneTaskIndex(SaveData_GetSecondaryBlockThunk()) == 0x14) {
        MenuGraphics_SetSceneTaskIndex(0xb);
    }
    Graphics_ConfigureDisplayLayout(1);
    MI_CpuFill8(gEventScriptSceneTransitionAndResourceStateStorage, 0, 0xc);
    GraphicsHeap_Init(2);
    Scene_InitializeUiResources(2);
    Scene_BeginSharedResourceLoads(2);
    if (((B *)SaveData_GetSecondaryBlockThunk())->f) {
        EventScript_ResetResourcesAndQueueProgramZero();
    } else {
        EventScript_ResetSavedSceneRuntimeState();
    }
    EventScript_LoadResourcesFromSavedSelection(0);
}
