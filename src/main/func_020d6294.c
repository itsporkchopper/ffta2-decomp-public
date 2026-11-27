#include "types.h"
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
void func_020d6294(u32 k, u8 v)
{
    u8 *p = Scene3D_GetEnvironmentLayer(k);
    if (p != 0) {
        p[6] = v;
    }
}
