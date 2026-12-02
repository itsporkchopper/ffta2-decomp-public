#include "types.h"
extern u8 *gResourceLoadBufferLoadingMask[];
extern void UiObj_SetDrawPriority(u8 *object, s32 drawPriority);
void UiWindow_SetDefaultNumericWindowDrawPriority(s32 drawPriority)
{
    u8 *defaultNumericWindow = gResourceLoadBufferLoadingMask[1];
    if (defaultNumericWindow == 0) {
        return;
    }
    UiObj_SetDrawPriority(defaultNumericWindow, drawPriority);
}
