#include "types.h"
typedef struct { u8 p0[0xc8]; u32 f0 : 1; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerFogEnabled();
void Map_SetLayerFogEnabled(s32 layer, u8 enabled)
{
    Map_IsInitialized();
    switch (layer) {
    case 0:
        gMapControl->f0 = enabled;
        break;
    case 1:
    case 2:
        Scene3D_SetEnvironmentLayerFogEnabled(layer, enabled);
        break;
    }
}
