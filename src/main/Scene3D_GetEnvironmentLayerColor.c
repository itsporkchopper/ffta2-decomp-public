#include "types.h"
extern u8 *data_021315e4;
extern u8 *Scene3D_GetEnvironmentLayer(u32 k);
u8 *Scene3D_GetEnvironmentLayerColor(u32 k)
{
    u8 *p;
    if (data_021315e4 == 0) {
        return 0;
    }
    p = Scene3D_GetEnvironmentLayer(k);
    if (p != 0) {
        return p + 0xc;
    }
    return 0;
}
