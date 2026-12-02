#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
u8 Scene3D_GetEnvironmentLayerAlpha(u32 layerIndex)
{
    u8 *layer = Scene3D_GetEnvironmentLayer(layerIndex);
    if (layer != 0) {
        return layer[6];
    }
    return 0;
}
