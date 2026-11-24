#include "types.h"

extern void *EfxSequenceResource_GetOrCreate(s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void EfxSequenceResource_UpdateLastSelector(void *, s32);

u8 *EfxSequenceResource_CopyHeader(u8 *source)
{
    void *descriptor = EfxSequenceResource_GetOrCreate(source[1]);
    MI_CpuCopy8(source + 4, descriptor, 0x2c);
    EfxSequenceResource_UpdateLastSelector(descriptor, 0);
    return source + 0x70;
}
