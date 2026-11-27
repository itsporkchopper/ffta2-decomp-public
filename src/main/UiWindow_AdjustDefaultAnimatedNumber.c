#include "types.h"
extern u8 *gResourceLoadBufferLoadingMask[];
extern void UiWindow_AdjustAnimatedNumber(u8 *o, s32 d, s32 e);
void UiWindow_AdjustDefaultAnimatedNumber(s32 d)
{
    UiWindow_AdjustAnimatedNumber(gResourceLoadBufferLoadingMask[1], d, 0);
}
