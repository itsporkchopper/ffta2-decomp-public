#include "types.h"

extern struct { u8 pad[0x44]; s32 f44; s32 f48; } data_0212eacc;

void Graphics_ConfigureFullscreenOverlay(s32 a, s32 b)
{
    data_0212eacc.f44 = a;
    data_0212eacc.f48 = b;
}
