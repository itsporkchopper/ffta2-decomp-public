#include "types.h"
typedef struct { u8 p0[0xd3]; u8 fd3; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerColorIntensity();
void Map_SetLayerColorIntensity(s32 layerIndex, u8 colorIntensity)
{
    Map_IsInitialized();
    switch (layerIndex) {
    case 0:
        gMapControl->fd3 = colorIntensity;
        break;
    case 1:
    case 2:
        Scene3D_SetEnvironmentLayerColorIntensity(layerIndex, colorIntensity);
        break;
    }
}
