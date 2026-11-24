#include "types.h"

extern u32 gNnsSoundResourceLocks[];

void NNS_SndFreeAlarm(u32 n)
{
    gNnsSoundResourceLocks[1] &= ~(1 << n);
}
