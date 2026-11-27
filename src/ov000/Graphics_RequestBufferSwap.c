#include "types.h"

extern u32 gGraphicsBufferSwapPendingState;

void Graphics_RequestBufferSwap(void) {
    *(vu32 *)0x4000540 = 1;
    gGraphicsBufferSwapPendingState = 1;
}
