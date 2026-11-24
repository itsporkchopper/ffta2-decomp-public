#include "types.h"

extern void *EfxSequenceResource_GetOrCreate(s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void EfxSequenceResource_UpdateLastSelector(void *, s32);

u8 *EfxSequenceResource_CopyHeader(u8 *p)
{
    void *q = EfxSequenceResource_GetOrCreate(p[1]);
    MI_CpuCopy8(p + 4, q, 0x2c);
    EfxSequenceResource_UpdateLastSelector(q, 0);
    return p + 0x70;
}
