#include "types.h"
typedef struct { u16 a, b, viewAngle; } EnvironmentLayerView;
extern EnvironmentLayerView *Scene3D_GetEnvironmentLayer(u32 k);
BOOL Scene3D_SetEnvironmentLayerViewAngle(u32 layerIndex, u16 viewAngle)
{
    EnvironmentLayerView *layer = Scene3D_GetEnvironmentLayer(layerIndex);
    if (layer == 0) {
        return 0;
    }
    layer->viewAngle = viewAngle;
    return 1;
}
