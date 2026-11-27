#include "types.h"
extern s32 data_021315e4;
extern s32 Map_IsInitialized(void);
BOOL Scene3D_HasMapEnvironmentContext(void)
{
    if (Map_IsInitialized() == 0) {
        return 0;
    }
    return data_021315e4 != 0;
}
