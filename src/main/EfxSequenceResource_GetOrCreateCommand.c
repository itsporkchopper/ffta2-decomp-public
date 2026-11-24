#include "types.h"

extern void *EfxSequenceResource_GetOrCreate(s32);
extern u32 EfxCommandResource_GetOrCreate(void *, s32);

u32 EfxSequenceResource_GetOrCreateCommand(s32 resourceIndex, s32 commandIndex)
{
    void *descriptor = EfxSequenceResource_GetOrCreate(resourceIndex);
    if (descriptor == 0) return 0;
    return EfxCommandResource_GetOrCreate(descriptor, commandIndex);
}
