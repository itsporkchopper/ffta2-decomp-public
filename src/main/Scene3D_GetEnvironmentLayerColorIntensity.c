#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
u8 Scene3D_GetEnvironmentLayerColorIntensity(u32 k)
{
    u8 *p = Scene3D_GetEnvironmentLayerColor(k);
    if (p != 0) {
        return p[3];
    }
    return 0;
}
