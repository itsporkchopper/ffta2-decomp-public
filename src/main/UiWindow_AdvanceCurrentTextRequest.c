#include "types.h"
typedef struct { u8 pad[0x7c]; u8 st; u8 pad2; u8 activeRequestIndex; u8 p3; void *textRequests[1]; } AlternatingTextRequestHostView;
typedef struct { u32 pad[6]; AlternatingTextRequestHostView *f18; AlternatingTextRequestHostView *alternatingTextRequestHost; AlternatingTextRequestHostView *f20; } UiWindowsRegistryPrefixView;
extern UiWindowsRegistryPrefixView gUiWindows;
extern void UiSequence_TryAdvanceWindowRequest(void *);
void UiWindow_AdvanceCurrentTextRequest(void)
{
    AlternatingTextRequestHostView *host = gUiWindows.alternatingTextRequestHost;
    if (host == 0 || host->activeRequestIndex == 0xff) return;
    UiSequence_TryAdvanceWindowRequest(host->textRequests[host->activeRequestIndex]);
    host->activeRequestIndex = 0xff;
}
