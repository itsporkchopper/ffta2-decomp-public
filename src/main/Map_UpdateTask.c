#include "types.h"
typedef struct { u32 p[3]; s32 stateFlags; } G;
typedef struct { u32 p[2]; s32 taskState; } S;
extern G *gMapControl;
extern void Map_InitContext(void);
extern void Map_ProcessRuntimeState(void);
extern void Scene3D_UpdateWeatherAndBackdropState(void);
void Map_UpdateTask(S *task)
{
    switch (task->taskState) {
    case 0:
        Map_InitContext();
        task->taskState = 1;
        break;
    case 1:
        Map_ProcessRuntimeState();
        if (gMapControl == 0) return;
        if (((s32)((u32)gMapControl->stateFlags << 26) >> 31) == 0) return;
        Scene3D_UpdateWeatherAndBackdropState();
        break;
    }
}
