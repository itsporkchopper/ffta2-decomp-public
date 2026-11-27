#include "types.h"

typedef struct { u32 pad : 9; s32 f : 1; } B;

extern u8 data_0212ee1e[];
extern void *func_020bca7c(void);
extern s32 func_021013e4(void *p);
extern void func_021013d4(s32 a);
extern void Graphics_ConfigureDisplayLayout(s32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void GraphicsHeap_Init(s32 a);
extern void Scene_InitializeUiResources(s32 a);
extern void Scene_BeginSharedResourceLoads(s32 a);
extern void EventScript_ResetResourcesAndQueueProgramZero(void);
extern void func_02088680(void);
extern void EventScript_LoadResourcesFromSavedSelection(s32 a);

void EventScript_InitializeSceneResources(void)
{
    if (func_021013e4(func_020bca7c()) == 0x14) {
        func_021013d4(0xb);
    }
    Graphics_ConfigureDisplayLayout(1);
    MI_CpuFill8(data_0212ee1e, 0, 0xc);
    GraphicsHeap_Init(2);
    Scene_InitializeUiResources(2);
    Scene_BeginSharedResourceLoads(2);
    if (((B *)func_020bca7c())->f) {
        EventScript_ResetResourcesAndQueueProgramZero();
    } else {
        func_02088680();
    }
    EventScript_LoadResourcesFromSavedSelection(0);
}
