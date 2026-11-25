#include "types.h"

typedef struct { void *sequences[16]; u32 f40; u32 f44; } H;
typedef struct { u32 f0; void *descriptors[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern H *gEfxCurrentSequenceSlots;
extern void *Mem_AllocTailByCategory(s32, s32);
extern void EfxSequence_Init(void *, void *);

void Efx_AttachSequenceResource(s32 resourceIndex)
{
    s32 i;
    if (gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] == 0) return;
    i = 0;
    {
        H *slots = gEfxCurrentSequenceSlots;
        goto cond;
body:
        if (slots->sequences[i] == 0) {
            gEfxCurrentSequenceSlots->sequences[i] = Mem_AllocTailByCategory(0x78, 0);
            EfxSequence_Init(gEfxCurrentSequenceSlots->sequences[i], gEfxCurrentSequenceResourceTable->descriptors[resourceIndex]);
            return;
        }
        i++;
cond:
        if (i < 0x10) goto body;
    }
}
