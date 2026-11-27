#include "types.h"

extern u32 data_027e106c;

void Graphics_SetBufferSwapPending(u32 v) {
    data_027e106c = v;
}
