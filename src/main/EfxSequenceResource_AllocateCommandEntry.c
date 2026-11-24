#include "types.h"

extern void *EfxSequenceResource_GetOrCreateCommand(s32, s32);
extern u32 EfxCommandResource_AllocateEntry(void *, s32, s32, s32);

u32 EfxSequenceResource_AllocateCommandEntry(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    void *p = EfxSequenceResource_GetOrCreateCommand(a, b);
    if (p == 0) return 0;
    return EfxCommandResource_AllocateEntry(p, c, d, e);
}
