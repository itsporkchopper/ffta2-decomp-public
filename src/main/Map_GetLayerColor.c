#include "types.h"
typedef struct { u8 p0[0xd0]; u8 red, green, blue; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern u16 Scene3D_GetEnvironmentLayerPackedColor();
u16 Map_GetLayerColor(s32 layerIndex)
{
    G *mapControl;
    if (Map_IsInitialized() == 0) return 0;
    switch (layerIndex) {
    case 0:
        mapControl = gMapControl;
        return mapControl->red | (mapControl->green << 5) | (mapControl->blue << 10);
    case 1:
    case 2:
        return Scene3D_GetEnvironmentLayerPackedColor(layerIndex);
    }
    return 0;
}
