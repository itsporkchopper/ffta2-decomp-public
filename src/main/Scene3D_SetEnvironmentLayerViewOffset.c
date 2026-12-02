#include "types.h"
typedef struct { u16 viewOffsetX, viewOffsetY; } EnvironmentLayerView;
extern EnvironmentLayerView *Scene3D_GetEnvironmentLayer(u32 k);
BOOL Scene3D_SetEnvironmentLayerViewOffset(u32 layerIndex, u16 viewOffsetX, u16 viewOffsetY)
{
    EnvironmentLayerView *layer = Scene3D_GetEnvironmentLayer(layerIndex);
    if (layer == 0) {
        return 0;
    }
    layer->viewOffsetX = viewOffsetX;
    layer->viewOffsetY = viewOffsetY;
    return 1;
}
