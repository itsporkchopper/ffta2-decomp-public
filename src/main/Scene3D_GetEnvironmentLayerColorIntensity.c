#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
u8 Scene3D_GetEnvironmentLayerColorIntensity(u32 layerIndex)
{
    u8 *layerColor = Scene3D_GetEnvironmentLayerColor(layerIndex);
    if (layerColor != 0) {
        return layerColor[3];
    }
    return 0;
}
