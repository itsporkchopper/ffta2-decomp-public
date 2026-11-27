#include "types.h"

extern u32 data_027e106c;

void Graphics_RequestBufferSwap(void) {
    *(vu32 *)0x4000540 = 1;
    data_027e106c = 1;
}
