#include "types.h"
extern s32 Map_IsInitialized();
extern s32 Scene3D_GetEnvironmentLayerAlpha();
s32 Map_GetEnvironmentLayerAlpha(s32 layerIndex)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (layerIndex) {
    case 0:
        return 0x1f;
    case 1:
    case 2:
        return Scene3D_GetEnvironmentLayerAlpha(layerIndex);
    }
    return 0;
}
