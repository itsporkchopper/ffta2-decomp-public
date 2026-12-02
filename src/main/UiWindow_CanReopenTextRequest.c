#include "types.h"

extern s32 UiWindow_QueryRequestLifecycleCode(void *requestWindow);

s32 UiWindow_CanReopenTextRequest(void *requestWindow)
{
    if (requestWindow == 0) return 0;
    switch (UiWindow_QueryRequestLifecycleCode(requestWindow)) {
    case 0:
    case 1:
    case 6:
        return 1;
    default:
        return 0;
    }
}
