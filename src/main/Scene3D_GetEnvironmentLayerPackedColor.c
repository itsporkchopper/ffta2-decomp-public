#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
u16 Scene3D_GetEnvironmentLayerPackedColor(u32 layerIndex)
{
    u8 *layerColor = Scene3D_GetEnvironmentLayerColor(layerIndex);
    if (layerColor == 0) {
        return 0;
    }
    return layerColor[0] | (layerColor[1] << 5) | (layerColor[2] << 10);
}
