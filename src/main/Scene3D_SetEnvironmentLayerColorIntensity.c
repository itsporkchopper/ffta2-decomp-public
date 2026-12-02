#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
void Scene3D_SetEnvironmentLayerColorIntensity(u32 layerIndex, u8 intensity)
{
    u8 *layerColor = Scene3D_GetEnvironmentLayerColor(layerIndex);
    if (layerColor != 0) {
        layerColor[3] = intensity;
    }
}
