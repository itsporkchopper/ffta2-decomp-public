#include "types.h"
extern s32 gScene3DEnvironmentContextPointerStorage;
extern s32 Map_IsInitialized(void);
BOOL Scene3D_HasMapEnvironmentContext(void)
{
    if (Map_IsInitialized() == 0) {
        return 0;
    }
    return gScene3DEnvironmentContextPointerStorage != 0;
}
