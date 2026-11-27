#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
u16 Scene3D_GetEnvironmentLayerPackedColor(u32 k)
{
    u8 *p = Scene3D_GetEnvironmentLayerColor(k);
    if (p == 0) {
        return 0;
    }
    return p[0] | (p[1] << 5) | (p[2] << 10);
}
