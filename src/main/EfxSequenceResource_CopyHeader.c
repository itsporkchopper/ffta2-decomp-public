#include "efx_sequence_resource.h"

extern void MI_CpuCopy8(void *, void *, s32);

u8 *EfxSequenceResource_CopyHeader(u8 *source)
{
    EfxSequenceResourceDescriptor *descriptor = EfxSequenceResource_GetOrCreate(source[1]);
    MI_CpuCopy8(source + 4, descriptor, sizeof(descriptor->header));
    EfxSequenceResource_UpdateLastSelector(descriptor, 0);
    return source + 0x70;
}
