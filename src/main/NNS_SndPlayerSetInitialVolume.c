#include "types.h"

void NNS_SndPlayerSetInitialVolume(u8 **handle, u32 initialVolume)
{
    if (((void *volatile *)handle)[0] != 0) {
        handle[0][0x40] = initialVolume;
    }
}
