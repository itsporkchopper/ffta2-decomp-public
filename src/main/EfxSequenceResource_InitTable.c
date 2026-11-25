#include "types.h"

typedef struct { u32 count; u32 descriptors[128]; } T;
extern T *gEfxCurrentSequenceResourceTable;

void EfxSequenceResource_InitTable(void)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    gEfxCurrentSequenceResourceTable->descriptors[i] = z;
    i++;
cond:
    if (i < 0x80) goto body;
    gEfxCurrentSequenceResourceTable->count = 0;
}
