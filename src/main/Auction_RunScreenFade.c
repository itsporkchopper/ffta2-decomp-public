#include "types.h"
extern void Graphics_RequestScreenFadeFromFlags(u32 a, u32 b, u32 c);
extern u32 Graphics_IsLastRequestedScreenFadeComplete(void);
#pragma opt_propagation off
void Auction_RunScreenFade(void (**o)(u32), u32 b)
{
    u32 one;
    Graphics_RequestScreenFadeFromFlags(b, 0x10, 0);
    one = 1;
w:
    if (Graphics_IsLastRequestedScreenFadeComplete() == 0) {
        ((void (*)(u32))((u32 *)o)[3])(one);
        goto w;
    }
}
