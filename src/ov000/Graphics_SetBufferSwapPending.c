#include "types.h"

extern u32 gGraphicsBufferSwapPendingState;

void Graphics_SetBufferSwapPending(u32 bufferSwapPending) {
    gGraphicsBufferSwapPendingState = bufferSwapPending;
}
