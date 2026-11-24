#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
extern H *gEfxCurrentSequenceSlots;
extern void EfxSequence_ClearCommands(void *);
extern void Mem_FreeAny(void *);

void Efx_ClearSequenceContexts(void)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    if (gEfxCurrentSequenceSlots->a[i] != 0) {
        EfxSequence_ClearCommands(gEfxCurrentSequenceSlots->a[i]);
        Mem_FreeAny(gEfxCurrentSequenceSlots->a[i]);
        gEfxCurrentSequenceSlots->a[i] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
}
