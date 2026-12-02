#include "types.h"
extern u32 gResourceLoadBufferLoadingMask[];
u32 UiWindow_GetNumericWindowForDisplayType(s32 displayType) {
    if (displayType == 3) return gResourceLoadBufferLoadingMask[2]; else return gResourceLoadBufferLoadingMask[1];
}
