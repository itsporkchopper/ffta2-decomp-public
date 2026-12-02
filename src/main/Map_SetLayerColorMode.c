#include "types.h"
typedef struct { u8 p0[0xcc]; s32 fcc; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerColorMode();
void Map_SetLayerColorMode(s32 layerIndex, s32 colorMode)
{
    Map_IsInitialized();
    switch (layerIndex) {
    case 0:
        gMapControl->fcc = colorMode;
        break;
    case 1:
        Scene3D_SetEnvironmentLayerColorMode(layerIndex, colorMode);
        break;
    }
}
