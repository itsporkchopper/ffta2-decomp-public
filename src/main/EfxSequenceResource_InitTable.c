#include "types.h"

typedef struct { u32 count; u32 descriptors[128]; } T;
extern T *data_02128f34;

void EfxSequenceResource_InitTable(void)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    data_02128f34->descriptors[i] = z;
    i++;
cond:
    if (i < 0x80) goto body;
    data_02128f34->count = 0;
}
