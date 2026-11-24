#include "types.h"

extern void EfxCommandResource_Release(void *, s32);
extern void EfxSequenceResource_InitDescriptor(void *);

void EfxSequenceResource_ResetDescriptor(void **o, u8 id)
{
    s32 i = 0;
    goto cond;
body:
    if (o[i + 11] != 0) EfxCommandResource_Release(o, i);
    i++;
cond:
    if (i < 0x10) goto body;
    EfxSequenceResource_InitDescriptor(o);
    *(u8 *)o = id;
}
