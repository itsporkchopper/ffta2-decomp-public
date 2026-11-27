#include "types.h"
extern u32 gGraphicsProjectionMatrixInitialized;
extern u8 gGraphicsProjectionMatrix[];
u8 *Graphics_GetProjectionMatrixStorage(void)
{
    gGraphicsProjectionMatrixInitialized = 1;
    return gGraphicsProjectionMatrix;
}
