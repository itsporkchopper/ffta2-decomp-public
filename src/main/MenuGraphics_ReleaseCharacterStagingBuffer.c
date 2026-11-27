#include "types.h"

extern s32 data_0212eacc;

void MenuGraphics_ReleaseCharacterStagingBuffer(u32 p)
{
    if (p != 0x6898000 || data_0212eacc == 0) {
        return;
    }
    data_0212eacc = 0;
}
