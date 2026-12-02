#include "types.h"

extern void Efx_InitializeSceneRuntime(void);
extern void EventScript_RequestQueueStart(void);
extern void EventScript_SetSceneMode(s32 sceneMode);

void EventScript_StartSceneQueue(void)
{
    Efx_InitializeSceneRuntime();
    EventScript_RequestQueueStart();
    EventScript_SetSceneMode(9);
}
