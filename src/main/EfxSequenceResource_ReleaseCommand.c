#include "types.h"

typedef struct { u32 count; void *descriptors[128]; } TT;
extern TT *data_02128f34;
extern void EfxCommandResource_Release(void *, s32);

void EfxSequenceResource_ReleaseCommand(s32 resourceIndex, s32 commandIndex)
{
    if (data_02128f34->descriptors[resourceIndex] == 0) return;
    EfxCommandResource_Release(data_02128f34->descriptors[resourceIndex], commandIndex);
}
