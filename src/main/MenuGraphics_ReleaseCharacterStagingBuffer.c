#include "types.h"

extern s32 gMenuGraphicsCharacterStagingBufferReserved;

void MenuGraphics_ReleaseCharacterStagingBuffer(u32 stagingBufferAddress)
{
    if (stagingBufferAddress != 0x6898000 || gMenuGraphicsCharacterStagingBufferReserved == 0) {
        return;
    }
    gMenuGraphicsCharacterStagingBufferReserved = 0;
}
