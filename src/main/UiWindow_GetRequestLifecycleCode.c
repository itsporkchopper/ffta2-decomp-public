#include "types.h"

typedef struct { u8 p0[0xa3]; u8 requestLifecycleState; } UiRequestWindowStatePrefixView;

s32 UiWindow_GetRequestLifecycleCode(UiRequestWindowStatePrefixView *requestWindow, s32 a)
{
    if (requestWindow == 0) {
        return 0;
    }
    switch (requestWindow->requestLifecycleState) {
    case 0:
        return 1;
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        if (a == -1) {
            return 6;
        }
        return 5;
    case 0x80:
        return 0;
    default:
        return 0;
    }
}
