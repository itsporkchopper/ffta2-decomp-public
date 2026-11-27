#include "types.h"
typedef struct { u8 p0[0xd0]; u8 f0, f1, f2; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerColor();
void Map_SetLayerColor(s32 a, s32 b)
{
    Map_IsInitialized();
    switch (a) {
    case 0:
        gMapControl->f0 = b & 0x1f;
        gMapControl->f1 = (b & 0x3e0) >> 5;
        gMapControl->f2 = (b & 0x7c00) >> 10;
        break;
    case 1:
    case 2:
        Scene3D_SetEnvironmentLayerColor(a, b);
        break;
    }
}
