#include "types.h"

extern void *UiWindow_FindActiveSharedMessageWindow(void);
extern void UiWindow_HideAndOptionallyClearSharedMessageWindow(void *p, s32 a);

void UiWindow_HideSharedMessageWindow(void)
{
    void *p = UiWindow_FindActiveSharedMessageWindow();

    if (p == 0) return;
    UiWindow_HideAndOptionallyClearSharedMessageWindow(p, 0);
}
