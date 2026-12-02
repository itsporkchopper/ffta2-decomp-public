#include "types.h"
extern u8 *gUiWindowNumericWindows[];
u8 *UiWindow_FindNumericWindowByKind(s32 windowKind) {
    s32 numericWindowIndex = 0;
    goto cond;
body:
    {
        u8 *numericWindow = gUiWindowNumericWindows[numericWindowIndex];
        if (numericWindow != 0) {
            if (windowKind == 6) return numericWindow;
            if (*(s32 *)(numericWindow + 0x7c) == windowKind) return numericWindow;
        }
    }
    numericWindowIndex++;
cond:
    if (numericWindowIndex < 2) goto body;
    return 0;
}
