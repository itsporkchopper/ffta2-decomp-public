#include "types.h"

void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 polygonId, u32 fogEnabled)
{
    u32 clearColorValue = color | (alpha << 16) | (polygonId << 24);
    if (fogEnabled) {
        clearColorValue |= 0x8000;
    }
    *(vu32 *)0x4000350 = clearColorValue;
    *(vu16 *)0x4000354 = depth;
}
