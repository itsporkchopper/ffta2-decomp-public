#include "types.h"

extern s32 UiWindow_GetRequestObjectId(u8 *requestWindow);
extern u32 UiWindow_GetRequestLifecycleCode(u8 *requestWindow, s32 v);

u32 UiWindow_QueryRequestLifecycleCode(u8 *requestWindow)
{
    if (requestWindow == 0) return 0;
    switch (requestWindow[0x80] - 0x80) {
    case 0: case 1: case 2: case 3: case 4:
        return UiWindow_GetRequestLifecycleCode(requestWindow, UiWindow_GetRequestObjectId(requestWindow));
    }
    return 0;
}
