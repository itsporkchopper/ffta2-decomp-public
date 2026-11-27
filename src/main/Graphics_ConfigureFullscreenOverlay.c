#include "types.h"

extern struct { u8 pad[0x44]; s32 f44; s32 f48; } gMenuGraphicsCharacterStagingBufferReserved;

void Graphics_ConfigureFullscreenOverlay(s32 a, s32 b)
{
    gMenuGraphicsCharacterStagingBufferReserved.f44 = a;
    gMenuGraphicsCharacterStagingBufferReserved.f48 = b;
}
