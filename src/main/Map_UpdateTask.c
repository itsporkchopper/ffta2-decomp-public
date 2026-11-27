#include "types.h"
typedef struct { u32 p[3]; s32 f0c; } G;
typedef struct { u32 p[2]; s32 f8; } S;
extern G *gMapControl;
extern void Map_InitContext(void);
extern void Map_ProcessRuntimeState(void);
extern void Scene3D_UpdateWeatherAndBackdropState(void);
void Map_UpdateTask(S *s)
{
    switch (s->f8) {
    case 0:
        Map_InitContext();
        s->f8 = 1;
        break;
    case 1:
        Map_ProcessRuntimeState();
        if (gMapControl == 0) return;
        if (((gMapControl->f0c << 26) >> 31) == 0) return;
        Scene3D_UpdateWeatherAndBackdropState();
        break;
    }
}
