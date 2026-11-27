#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
void Scene3D_SetEnvironmentLayerAlpha(u32 k, u8 v)
{
    u8 *p = Scene3D_GetEnvironmentLayer(k);
    if (p != 0) {
        p[6] = v;
    }
}
