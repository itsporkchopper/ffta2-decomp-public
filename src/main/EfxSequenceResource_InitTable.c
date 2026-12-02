#include "efx_sequence_resource.h"

void EfxSequenceResource_InitTable(void)
{
    s32 i = 0;
    goto cond;
body:
    gEfxCurrentSequenceResourceTable->descriptors[i] = 0;
    i++;
cond:
    if (i < 0x80) goto body;
    gEfxCurrentSequenceResourceTable->count = 0;
}
