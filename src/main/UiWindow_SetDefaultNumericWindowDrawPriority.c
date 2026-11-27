#include "types.h"
extern u8 *gResourceLoadBufferLoadingMask[];
extern void UiObj_SetDrawPriority(u8 *o, s32 a);
void UiWindow_SetDefaultNumericWindowDrawPriority(s32 a)
{
    u8 *o = gResourceLoadBufferLoadingMask[1];
    if (o == 0) {
        return;
    }
    UiObj_SetDrawPriority(o, a);
}
