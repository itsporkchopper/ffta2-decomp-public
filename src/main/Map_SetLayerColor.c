#include "types.h"
typedef struct { u8 p0[0xd0]; u8 red, green, blue; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerColor();
void Map_SetLayerColor(s32 layerIndex, s32 packedColor)
{
    Map_IsInitialized();
    switch (layerIndex) {
    case 0:
        gMapControl->red = packedColor & 0x1f;
        gMapControl->green = (packedColor & 0x3e0) >> 5;
        gMapControl->blue = (packedColor & 0x7c00) >> 10;
        break;
    case 1:
    case 2:
        Scene3D_SetEnvironmentLayerColor(layerIndex, packedColor);
        break;
    }
}
