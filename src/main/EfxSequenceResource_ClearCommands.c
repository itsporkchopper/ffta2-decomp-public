#include "types.h"

extern void EfxCommandResource_ClearEntries(void *);
extern void Mem_FreeAny(void *);

void EfxSequenceResource_ClearCommands(void **descriptorWords)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    if (descriptorWords[i + 11] != 0) {
        EfxCommandResource_ClearEntries(descriptorWords[i + 11]);
        Mem_FreeAny(descriptorWords[i + 11]);
        descriptorWords[i + 11] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
}
