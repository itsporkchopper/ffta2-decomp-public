#include "types.h"

typedef struct E { s32 key, b; } E;
typedef struct G { s32 f0, head, tail; E referenceRecords[0x20]; } G;
extern G *data_02128b80;

void EfxNode_InitContext(void)
{
    s32 i = 0;
    data_02128b80->head = 0;
    data_02128b80->tail = 0;
    data_02128b80->f0 = 0;
    goto c;
b:
    data_02128b80->referenceRecords[i].key = -1;
    i++;
c:
    if (i < 0x20) goto b;
}
