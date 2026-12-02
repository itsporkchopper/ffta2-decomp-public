#include "types.h"
typedef struct { u32 a, b, colorMode; } EnvironmentLayerView;
extern EnvironmentLayerView *Scene3D_GetEnvironmentLayer(u32 k);
void Scene3D_SetEnvironmentLayerColorMode(u32 layerIndex, u32 colorMode)
{
    EnvironmentLayerView *layer = Scene3D_GetEnvironmentLayer(layerIndex);
    if (layer != 0) {
        layer->colorMode = colorMode;
    }
}
