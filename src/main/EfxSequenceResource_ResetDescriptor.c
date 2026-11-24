#include "types.h"

extern void EfxCommandResource_Release(void *, s32);
extern void EfxSequenceResource_InitDescriptor(void *);

void EfxSequenceResource_ResetDescriptor(void **descriptorWords, u8 resourceIndex)
{
    s32 i = 0;
    goto cond;
body:
    if (descriptorWords[i + 11] != 0) EfxCommandResource_Release(descriptorWords, i);
    i++;
cond:
    if (i < 0x10) goto body;
    EfxSequenceResource_InitDescriptor(descriptorWords);
    *(u8 *)descriptorWords = resourceIndex;
}
