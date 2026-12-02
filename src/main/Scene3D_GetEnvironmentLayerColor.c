#include "types.h"
extern u8 *gScene3DEnvironmentContextPointerStorage;
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
u8 *Scene3D_GetEnvironmentLayerColor(u32 layerIndex)
{
    u8 *layer;
    if (gScene3DEnvironmentContextPointerStorage == 0) {
        return 0;
    }
    layer = Scene3D_GetEnvironmentLayer(layerIndex);
    if (layer != 0) {
        return layer + 0xc;
    }
    return 0;
}
