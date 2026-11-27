#include "types.h"
extern u8 *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
u8 *Scene3D_GetEnvironmentLayer(u32 k)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    switch (k) {
    case 1:
        return gScene3DEnvironmentContextPointerStorage + 0x18;
    case 2:
        return gScene3DEnvironmentContextPointerStorage + 0x28;
    default:
        return 0;
    }
}
