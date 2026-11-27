#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
extern void Scene_SetSubmode();
extern void EventScript_ReleaseResourcesAndResetSelection();
extern void EventScript_SetSavedResourceSelection();
extern void SaveData_UpdateSceneLoadParameters();
void EventScript_ResetAndSelectSceneResources(u16 a, s32 b, s32 c)
{
    Scene_SetSubmode(0);
    EventScript_ReleaseResourcesAndResetSelection(1);
    gEventResources.h20 = a;
    EventScript_SetSavedResourceSelection(b);
    SaveData_UpdateSceneLoadParameters(c);
}
