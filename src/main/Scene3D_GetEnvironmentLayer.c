#include "types.h"
extern u8 *data_021315e4;
extern s32 Scene3D_HasMapEnvironmentContext(void);
u8 *Scene3D_GetEnvironmentLayer(u32 k)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    switch (k) {
    case 1:
        return data_021315e4 + 0x18;
    case 2:
        return data_021315e4 + 0x28;
    default:
        return 0;
    }
}
