#include "types.h"

extern u32 gGraphicsBufferSwapPendingState;

u32 Graphics_GetBufferSwapPending(void) {
    return gGraphicsBufferSwapPendingState;
}
