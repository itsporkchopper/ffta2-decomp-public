#include "types.h"
extern u8 *data_021315e4;
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern s32 func_020d5c7c(void);
BOOL func_020d5cb0(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (data_021315e4[0x44] == 5) {
        return 1;
    }
    if (func_020d5c7c() == 0) {
        return 0;
    }
    data_021315e4[0x44] = 5;
    return 1;
}
