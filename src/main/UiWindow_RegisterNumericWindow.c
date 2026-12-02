#include "types.h"
extern u32 gResourceLoadBufferLoadingMask[];
void UiWindow_RegisterNumericWindow(s32 displayType, u32 numericWindow) {
    if (displayType == 3) gResourceLoadBufferLoadingMask[2] = numericWindow; else gResourceLoadBufferLoadingMask[1] = numericWindow;
}
