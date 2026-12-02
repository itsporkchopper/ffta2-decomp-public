#include "types.h"

extern BOOL UiWindow_IsRequestComplete(u8 *requestAddress);
extern void UiWindow_DestroyRequest(u8 *requestAddress);

u8 *UiWindow_PollAndDestroyCompletedRequest(u8 *requestWindow)
{
    if (requestWindow == 0) return 0;
    if (UiWindow_IsRequestComplete(requestWindow) == 0) return requestWindow;
    UiWindow_DestroyRequest(requestWindow);
    return 0;
}
