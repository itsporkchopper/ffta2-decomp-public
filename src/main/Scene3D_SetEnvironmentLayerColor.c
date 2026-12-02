#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
void Scene3D_SetEnvironmentLayerColor(u32 layerIndex, u16 colorBgr555)
{
    u8 *layerColor = Scene3D_GetEnvironmentLayerColor(layerIndex);
    if (layerColor == 0) {
        return;
    }
    layerColor[0] = colorBgr555 & 0x1f;
    layerColor[1] = (colorBgr555 & 0x3e0) >> 5;
    layerColor[2] = (colorBgr555 & 0x7c00) >> 10;
}
