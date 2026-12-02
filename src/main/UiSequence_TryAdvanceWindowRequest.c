#include "types.h"

extern s32 UiWindow_QueryRequestLifecycleCode(void *requestWindow);
extern void UiSequence_RequestAdvance(void *requestAddress);

void UiSequence_TryAdvanceWindowRequest(void *p)
{
    s32 r;
    if (p == 0) return;
    r = UiWindow_QueryRequestLifecycleCode(p);
    if (r != 3 && r != 4) return;
    UiSequence_RequestAdvance(p);
}
