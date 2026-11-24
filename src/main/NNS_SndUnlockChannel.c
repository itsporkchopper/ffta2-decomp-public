#include "types.h"

extern u32 gNnsSoundResourceLocks[];
extern void SND_UnlockChannel(u32 a, u32 b);

void NNS_SndUnlockChannel(u32 m)
{
    if (m == 0) {
        return;
    }
    SND_UnlockChannel(m, 0);
    gNnsSoundResourceLocks[2] &= ~m;
}
