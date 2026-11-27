#include "types.h"

extern s32 gMenuGraphicsCharacterStagingBufferReserved;

u32 MenuGraphics_AcquireCharacterStagingBuffer(u32 size)
{
    if (size > 0x8000 || gMenuGraphicsCharacterStagingBufferReserved != 0) {
        return 0;
    }
    gMenuGraphicsCharacterStagingBufferReserved = 1;
    return 0x6898000;
}
