#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
void Scene3D_SetEnvironmentLayerColor(u32 k, u16 c)
{
    u8 *p = Scene3D_GetEnvironmentLayerColor(k);
    if (p == 0) {
        return;
    }
    p[0] = c & 0x1f;
    p[1] = (c & 0x3e0) >> 5;
    p[2] = (c & 0x7c00) >> 10;
}
