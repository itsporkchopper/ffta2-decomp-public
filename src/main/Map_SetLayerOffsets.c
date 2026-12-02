#include "types.h"
typedef struct { u32 p0[3]; u32 stateFlags; u8 p1[0x14]; s16 layerOffsetX, layerOffsetY; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern s32 Scene3D_SetEnvironmentLayerViewOffset();
s32 Map_SetLayerOffsets(s32 layerIndex, s16 offsetX, s16 offsetY)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (layerIndex) {
    case 0:
        if (gMapControl->layerOffsetX == offsetX && gMapControl->layerOffsetY == offsetY) break;
        gMapControl->layerOffsetX = offsetX;
        gMapControl->layerOffsetY = offsetY;
        gMapControl->stateFlags |= 0x80;
        break;
    case 1:
    case 2:
        return Scene3D_SetEnvironmentLayerViewOffset(layerIndex, offsetX, offsetY);
    }
    return 1;
}
