#include "types.h"

extern u8 *UiWindow_FindActiveSharedMessageWindow(s32 id);

s32 UiWindow_GetSharedMessageWindowUnit(s32 windowId)
{
    u8 *sharedMessageWindow = UiWindow_FindActiveSharedMessageWindow(windowId);

    if (sharedMessageWindow == 0) return 0;
    if (*(s32 *)(sharedMessageWindow + 0x7c) != windowId) return 0;
    return *(s32 *)(sharedMessageWindow + 0x80);
}
