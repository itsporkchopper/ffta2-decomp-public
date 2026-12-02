#include "types.h"
typedef struct { u8 p0[0x34]; s16 f34; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern s32 Scene3D_SetEnvironmentLayerViewAngle();
s32 Map_SetLayerRotation(s32 layerIndex, s16 rollAngleIndex)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (layerIndex) {
    case 0:
        gMapControl->f34 = rollAngleIndex;
        break;
    case 1:
    case 2:
        return Scene3D_SetEnvironmentLayerViewAngle(layerIndex, rollAngleIndex);
    }
    return 1;
}
