#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
u8 Scene3D_GetEnvironmentLayerAlpha(u32 k)
{
    u8 *p = Scene3D_GetEnvironmentLayer(k);
    if (p != 0) {
        return p[6];
    }
    return 0;
}
