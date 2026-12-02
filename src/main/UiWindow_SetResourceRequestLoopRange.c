#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 requestKind;
    u8 pad2[0xc8 - 0x81];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 loopEnabled : 1;
    u8 pad3[0xd4 - 0xcc];
    s32 loopStartBits;
    s32 loopEndBits;
} O;
void UiWindow_SetResourceRequestLoopRange(O *requestWindow, s32 *loopRange)
{
    if (requestWindow == 0) {
        return;
    }
    if (requestWindow->requestKind != 0x84) {
        return;
    }
    if (loopRange != 0) {
        requestWindow->loopEnabled = 1;
        requestWindow->loopStartBits = loopRange[0];
        requestWindow->loopEndBits = loopRange[1];
        return;
    }
    requestWindow->loopEnabled = 0;
}
