#include "types.h"

extern void *UiWindow_FindActiveSharedMessageWindow(s32 id);
extern void UiWindow_HideAndOptionallyClearSharedMessageWindow(void *window, s32 flag);

void UiWindow_HideSharedMessageWindow(s32 id)
{
    void *sharedMessageWindow = UiWindow_FindActiveSharedMessageWindow(id);

    if (sharedMessageWindow == 0) return;
    UiWindow_HideAndOptionallyClearSharedMessageWindow(sharedMessageWindow, 0);
}
