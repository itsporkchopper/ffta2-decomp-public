#include "types.h"
extern u8 *data_021315e4;
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern s32 Scene3D_IsEnvironmentReadyToActivate(void);
BOOL Scene3D_ActivateEnvironmentIfReady(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (data_021315e4[0x44] == 5) {
        return 1;
    }
    if (Scene3D_IsEnvironmentReadyToActivate() == 0) {
        return 0;
    }
    data_021315e4[0x44] = 5;
    return 1;
}
