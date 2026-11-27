#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
extern void EventScript_ReleaseResources();
extern void SaveData_UpdateSceneLoadParameters();
extern void EventScript_SetSavedResourceSelection();
void EventScript_ReleaseResourcesAndResetSelection(s32 a)
{
    EventScript_ReleaseResources();
    gEventResources.h20 = 0;
    if (a == 0) return;
    SaveData_UpdateSceneLoadParameters(0);
    EventScript_SetSavedResourceSelection(0);
}
