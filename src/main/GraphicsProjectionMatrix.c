#include "types.h"
u32 gGraphicsProjectionMatrixInitialized = 0;
u8 gGraphicsProjectionMatrix[0x40] = {0};
u8 *Graphics_GetProjectionMatrixIfInitialized(void)
{
    if (gGraphicsProjectionMatrixInitialized != 0) return gGraphicsProjectionMatrix;
    return 0;
}

u8 *Graphics_GetProjectionMatrixStorage(void)
{
    gGraphicsProjectionMatrixInitialized = 1;
    return gGraphicsProjectionMatrix;
}
