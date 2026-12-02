#include "menu_widget_kinds.h"
extern u32 UiWindow_IsRequestComplete(u32 requestAddress);
extern void UiWindow_DestroyRequest(u32 requestAddress);
void MenuWidget_PollAndReleaseHostMessageRequest(MenuWidgetMessageRequestHost *host)
{
    if (host->messageRequest == 0) return;
    if (UiWindow_IsRequestComplete(host->messageRequest) == 0) return;
    UiWindow_DestroyRequest(host->messageRequest);
    host->messageRequest = 0;
}
