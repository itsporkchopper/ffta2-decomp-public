#include "types.h"
extern s32 data_021315e4;
extern s32 func_0208f048(void);
BOOL func_020d3d18(void)
{
    if (func_0208f048() == 0) {
        return 0;
    }
    return data_021315e4 != 0;
}
