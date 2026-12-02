#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
void Scene3D_SetEnvironmentLayerAlpha(u32 layerIndex, u8 alpha)
{
    u8 *layer = Scene3D_GetEnvironmentLayer(layerIndex);
    if (layer != 0) {
        layer[6] = alpha;
    }
}
