#include "types.h"
extern u32 gResourceLoadBufferLoadingMask[];
void UiWindow_RegisterNumericWindow(s32 a, u32 b) {
    if (a == 3) gResourceLoadBufferLoadingMask[2] = b; else gResourceLoadBufferLoadingMask[1] = b;
}
