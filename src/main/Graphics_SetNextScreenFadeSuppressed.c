#include "types.h"

extern struct { u8 pad[0x2d0]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; } data_0212eb3c;

void Graphics_SetNextScreenFadeSuppressed(u32 mask, u32 v)
{
    if (mask & 1) {
        data_0212eb3c.b1 = v;
    }
    if (mask & 2) {
        data_0212eb3c.b2 = v;
    }
}
