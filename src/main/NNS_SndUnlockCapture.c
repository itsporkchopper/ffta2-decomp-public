#include "types.h"

extern u32 gNnsSoundResourceLocks[];

void NNS_SndUnlockCapture(u32 m)
{
    gNnsSoundResourceLocks[0] &= ~m;
}
