#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayerColor(u32 k);
void func_020d61f4(u32 k, u8 v)
{
    u8 *p = Scene3D_GetEnvironmentLayerColor(k);
    if (p != 0) {
        p[3] = v;
    }
}
