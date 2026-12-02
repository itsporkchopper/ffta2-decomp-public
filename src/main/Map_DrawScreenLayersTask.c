#include "types.h"
typedef struct { u32 p[3]; s32 f0c; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded(void);
extern void Scene3D_DrawScreenLayers(void);
void Map_DrawScreenLayersTask(void)
{
    if (Map_IsLoaded() == 0) return;
    if (((s32)((u32)gMapControl->f0c << 25) >> 31) == 0) return;
    Scene3D_DrawScreenLayers();
}
