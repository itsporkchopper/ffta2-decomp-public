#include "types.h"

typedef struct { u32 count; void *descriptors[128]; } TT;
extern TT *data_02128f34;
extern void *Mem_AllocByCategory(s32, s32);
extern void EfxSequenceResource_InitDescriptor(void *);
extern void EfxSequenceResource_ResetDescriptor(void *, s32);

void *EfxSequenceResource_GetOrCreate(s32 resourceIndex)
{
    void *descriptor;
    if (resourceIndex != 0) {
        descriptor = data_02128f34->descriptors[resourceIndex];
        if (descriptor != 0) return descriptor;
        goto alloc;
    } else {
        resourceIndex = 1;
        goto cond;
body:
        if (data_02128f34->descriptors[resourceIndex] == 0) {
alloc:
            descriptor = Mem_AllocByCategory(0x6c, 0);
            if (descriptor == 0) return 0;
            EfxSequenceResource_InitDescriptor(descriptor);
            EfxSequenceResource_ResetDescriptor(descriptor, resourceIndex);
            data_02128f34->descriptors[resourceIndex] = descriptor;
            data_02128f34->count++;
            return descriptor;
        }
        resourceIndex++;
cond:
        if (resourceIndex < 0x80) goto body;
    }
    return 0;
}
