#include "types.h"
extern u8 *gResourceLoadBufferLoadingMask[];
BOOL UiWindow_IsDefaultNumericWindowPresent(void)
{
    return gResourceLoadBufferLoadingMask[1] != 0;
}
