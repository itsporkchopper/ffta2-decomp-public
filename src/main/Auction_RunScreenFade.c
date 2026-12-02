#include "types.h"
extern void Graphics_RequestScreenFadeFromFlags(u32 fadeFlags, u32 fadeDuration, u32 unusedParameter);
extern u32 Graphics_IsLastRequestedScreenFadeComplete(void);
#pragma opt_propagation off
void Auction_RunScreenFade(void (**taskContext)(u32), u32 fadeFlags)
{
    u32 one;
    Graphics_RequestScreenFadeFromFlags(fadeFlags, 0x10, 0);
    one = 1;
w:
    if (Graphics_IsLastRequestedScreenFadeComplete() == 0) {
        ((void (*)(u32))((u32 *)taskContext)[3])(one);
        goto w;
    }
}
