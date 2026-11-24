#include "types.h"

void NNS_SndPlayerSetVolume(u8 **p, u32 v)
{
    if (((void *volatile *)p)[0] != 0) {
        p[0][0x41] = v;
    }
}
