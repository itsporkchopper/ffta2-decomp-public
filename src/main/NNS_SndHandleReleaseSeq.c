#include "types.h"

void NNS_SndHandleReleaseSeq(u32 **p)
{
    if (((void *volatile *)p)[0] == 0) {
        return;
    }
    *p[0] = 0;
    p[0] = 0;
}
