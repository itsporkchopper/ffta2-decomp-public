#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
extern H *gEfxCurrentSequenceSlots;

void Efx_InitSequenceContexts(void)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    gEfxCurrentSequenceSlots->a[i] = (void *)z;
    i++;
cond:
    if (i < 0x10) goto body;
    gEfxCurrentSequenceSlots->f40 = 0;
    gEfxCurrentSequenceSlots->f44 = 0;
}
