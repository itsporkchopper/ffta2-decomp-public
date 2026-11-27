#include "types.h"

extern struct { u8 pad[0x2d0]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; } gGraphicsCurrentScreenFadeValues;

void Graphics_SetNextScreenFadeSuppressed(u32 mask, u32 v)
{
    if (mask & 1) {
        gGraphicsCurrentScreenFadeValues.b1 = v;
    }
    if (mask & 2) {
        gGraphicsCurrentScreenFadeValues.b2 = v;
    }
}
