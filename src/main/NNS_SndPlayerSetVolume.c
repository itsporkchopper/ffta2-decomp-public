#include "types.h"

void NNS_SndPlayerSetVolume(u8 **handle, u32 volume)
{
    if (((void *volatile *)handle)[0] != 0) {
        handle[0][0x41] = volume;
    }
}
