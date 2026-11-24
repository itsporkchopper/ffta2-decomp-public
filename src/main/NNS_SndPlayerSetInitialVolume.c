#include "types.h"

void NNS_SndPlayerSetInitialVolume(u8 **p, u32 v)
{
    if (((void *volatile *)p)[0] != 0) {
        p[0][0x40] = v;
    }
}
