#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 requestKind;
    u8 pad2[0xc8 - 0x81];
    u32 b0 : 1;
    u32 paused : 1;
    u32 b2 : 1;
} O;
void UiWindow_SetResourceRequestPaused(O *resourceRequestDisplay, u32 paused)
{
    if (resourceRequestDisplay == 0) {
        return;
    }
    if (resourceRequestDisplay->requestKind != 0x84) {
        return;
    }
    resourceRequestDisplay->paused = paused;
}
