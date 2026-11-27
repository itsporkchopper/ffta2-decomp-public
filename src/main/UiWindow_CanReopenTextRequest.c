#include "types.h"

extern s32 UiWindow_QueryRequestLifecycleCode(void *p);

s32 UiWindow_CanReopenTextRequest(void *p)
{
    if (p == 0) return 0;
    switch (UiWindow_QueryRequestLifecycleCode(p)) {
    case 0:
    case 1:
    case 6:
        return 1;
    default:
        return 0;
    }
}
