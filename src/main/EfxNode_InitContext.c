#include "types.h"

typedef struct E { s32 key, b; } E;
typedef struct G { s32 f0, head, tail; E referenceRecords[0x20]; } G;
extern G *gEfxCurrentNodeContext;

void EfxNode_InitContext(void)
{
    s32 i = 0;
    gEfxCurrentNodeContext->head = 0;
    gEfxCurrentNodeContext->tail = 0;
    gEfxCurrentNodeContext->f0 = 0;
    goto c;
b:
    gEfxCurrentNodeContext->referenceRecords[i].key = -1;
    i++;
c:
    if (i < 0x20) goto b;
}
