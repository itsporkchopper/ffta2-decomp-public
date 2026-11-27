#include "types.h"
extern u32 UiWindow_IsRequestComplete(u32 a);
extern void UiWindow_DestroyRequest(u32 a);
void MenuWidget_PollAndReleaseHostMessageRequest(u8 *a)
{
    if (*(u32 *)(a + 0x88) == 0) return;
    if (UiWindow_IsRequestComplete(*(u32 *)(a + 0x88)) == 0) return;
    UiWindow_DestroyRequest(*(u32 *)(a + 0x88));
    *(u32 *)(a + 0x88) = 0;
}
