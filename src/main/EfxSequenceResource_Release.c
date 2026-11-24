#include "types.h"

typedef struct { u32 count; void *descriptors[128]; } TT;
extern TT *data_02128f34;
extern void EfxSequenceResource_ClearCommands(void *);
extern void Mem_FreeAny(void *);

void EfxSequenceResource_Release(s32 resourceIndex)
{
    void *descriptor = data_02128f34->descriptors[resourceIndex];
    if (descriptor == 0) return;
    EfxSequenceResource_ClearCommands(descriptor);
    Mem_FreeAny(descriptor);
    data_02128f34->descriptors[resourceIndex] = 0;
    data_02128f34->count--;
}
