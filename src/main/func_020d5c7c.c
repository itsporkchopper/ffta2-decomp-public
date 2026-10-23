#include "types.h"
extern u8 *data_021315e4;
extern s32 func_020d3d18(void);
BOOL func_020d5c7c(void)
{
    if (func_020d3d18() == 0) {
        return 0;
    }
    return data_021315e4[0x44] == 4;
}
