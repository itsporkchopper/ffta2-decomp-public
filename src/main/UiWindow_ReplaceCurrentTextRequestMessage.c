#include "types.h"
typedef struct { u8 pad[0x7e]; u8 activeRequestIndex; u8 p3; void *textRequests[1]; } AlternatingTextRequestHostView;
typedef struct { u32 pad[6]; AlternatingTextRequestHostView *f18; AlternatingTextRequestHostView *alternatingTextRequestHost; AlternatingTextRequestHostView *f20; } UiWindowsRegistryPrefixView;
extern UiWindowsRegistryPrefixView gUiWindows;
extern void UiWindow_ReplaceTextRequestMessage(void *, u32);
void UiWindow_ReplaceCurrentTextRequestMessage(u32 messageId)
{
    AlternatingTextRequestHostView *host = gUiWindows.alternatingTextRequestHost;
    if (host == 0 || host->activeRequestIndex == 0xff) return;
    UiWindow_ReplaceTextRequestMessage(host->textRequests[host->activeRequestIndex], messageId);
}
