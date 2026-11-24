#include "types.h"

extern u32 gNnsSoundResourceLocks[];

void NNSi_SndInitResourceMgr(void)
{
    gNnsSoundResourceLocks[2] = 0;
    gNnsSoundResourceLocks[0] = 0;
    gNnsSoundResourceLocks[1] = 0;
}
