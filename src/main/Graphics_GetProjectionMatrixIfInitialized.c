#include "types.h"
extern u32 gGraphicsProjectionMatrixInitialized;
extern u8 data_02128f50[];
u8 *Graphics_GetProjectionMatrixIfInitialized(void)
{
    if (gGraphicsProjectionMatrixInitialized != 0) return data_02128f50;
    return 0;
}
