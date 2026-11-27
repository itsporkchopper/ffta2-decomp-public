#include "types.h"
extern u8 *data_021315e4;
extern s32 Scene3D_HasMapEnvironmentContext(void);
BOOL func_020d5c7c(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    return data_021315e4[0x44] == 4;
}
