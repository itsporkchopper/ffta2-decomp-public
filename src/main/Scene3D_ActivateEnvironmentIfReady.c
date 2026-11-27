#include "types.h"
extern u8 *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern s32 Scene3D_IsEnvironmentReadyToActivate(void);
BOOL Scene3D_ActivateEnvironmentIfReady(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage[0x44] == 5) {
        return 1;
    }
    if (Scene3D_IsEnvironmentReadyToActivate() == 0) {
        return 0;
    }
    gScene3DEnvironmentContextPointerStorage[0x44] = 5;
    return 1;
}
