#include "types.h"
typedef struct { u8 p0[0xcc]; s32 fcc; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerColorMode();
void Map_SetLayerColorMode(s32 a, s32 b)
{
    Map_IsInitialized();
    switch (a) {
    case 0:
        gMapControl->fcc = b;
        break;
    case 1:
        Scene3D_SetEnvironmentLayerColorMode(a, b);
        break;
    }
}
