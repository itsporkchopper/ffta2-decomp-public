#include "types.h"
extern u32 gGraphicsProjectionMatrixInitialized;
extern u8 gGraphicsProjectionMatrix[];
u8 *Graphics_GetProjectionMatrixIfInitialized(void)
{
    if (gGraphicsProjectionMatrixInitialized != 0) return gGraphicsProjectionMatrix;
    return 0;
}
