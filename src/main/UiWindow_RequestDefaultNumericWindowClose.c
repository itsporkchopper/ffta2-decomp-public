#include "types.h"
extern u8 *gResourceLoadBufferLoadingMask[];
extern void UiWindow_RequestNumericWindowClose(u8 *o);
void UiWindow_RequestDefaultNumericWindowClose(void)
{
    UiWindow_RequestNumericWindowClose(gResourceLoadBufferLoadingMask[1]);
}
