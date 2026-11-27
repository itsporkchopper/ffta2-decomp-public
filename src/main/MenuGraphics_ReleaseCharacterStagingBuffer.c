#include "types.h"

extern s32 gMenuGraphicsCharacterStagingBufferReserved;

void MenuGraphics_ReleaseCharacterStagingBuffer(u32 p)
{
    if (p != 0x6898000 || gMenuGraphicsCharacterStagingBufferReserved == 0) {
        return;
    }
    gMenuGraphicsCharacterStagingBufferReserved = 0;
}
