#include "types.h"
typedef struct { u8 p0[0xd3]; u8 fd3; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern u8 Scene3D_GetEnvironmentLayerColorIntensity();
u8 Map_GetLayerColorIntensity(s32 layerIndex)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (layerIndex) {
    case 0:
        return gMapControl->fd3;
    case 1:
    case 2:
        return Scene3D_GetEnvironmentLayerColorIntensity(layerIndex);
    }
    return 0;
}
