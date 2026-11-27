#include "types.h"
extern u32 gGraphicsProjectionMatrixInitialized;
extern u8 data_02128f50[];
u8 *Graphics_GetProjectionMatrixStorage(void)
{
    gGraphicsProjectionMatrixInitialized = 1;
    return data_02128f50;
}
