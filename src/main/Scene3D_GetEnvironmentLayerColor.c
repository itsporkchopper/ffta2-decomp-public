#include "types.h"
extern u8 *gScene3DEnvironmentContextPointerStorage;
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
u8 *Scene3D_GetEnvironmentLayerColor(u32 k)
{
    u8 *p;
    if (gScene3DEnvironmentContextPointerStorage == 0) {
        return 0;
    }
    p = Scene3D_GetEnvironmentLayer(k);
    if (p != 0) {
        return p + 0xc;
    }
    return 0;
}
