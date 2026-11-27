#include "types.h"
typedef struct { u8 p0[0x34]; s16 f34; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern s32 Scene3D_SetEnvironmentLayerViewAngle();
s32 Map_SetLayerRotation(s32 a, s16 b)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        gMapControl->f34 = b;
        break;
    case 1:
    case 2:
        return Scene3D_SetEnvironmentLayerViewAngle(a, b);
    }
    return 1;
}
