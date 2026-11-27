#include "types.h"
extern u8 *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
BOOL Scene3D_IsEnvironmentReadyToActivate(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    return gScene3DEnvironmentContextPointerStorage[0x44] == 4;
}
