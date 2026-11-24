#include "types.h"

extern void *EfxSequenceResource_GetOrCreate(s32);
extern u32 EfxCommandResource_GetOrCreate(void *, s32);

u32 EfxSequenceResource_GetOrCreateCommand(s32 a, s32 b)
{
    void *p = EfxSequenceResource_GetOrCreate(a);
    if (p == 0) return 0;
    return EfxCommandResource_GetOrCreate(p, b);
}
