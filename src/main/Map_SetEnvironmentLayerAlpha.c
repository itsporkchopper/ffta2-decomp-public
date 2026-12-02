#include "types.h"
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerAlpha();
void Map_SetEnvironmentLayerAlpha(s32 layerIndex, s32 alpha)
{
    Map_IsInitialized();
    switch (layerIndex) {
    case 1:
    case 2:
        Scene3D_SetEnvironmentLayerAlpha(layerIndex, alpha);
        break;
    }
}
