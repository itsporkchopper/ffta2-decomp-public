#include "types.h"

typedef struct { u32 count; void *descriptors[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern void EfxSequenceResource_ClearCommands(void *);
extern void Mem_FreeAny(void *);

void EfxSequenceResource_Release(s32 resourceIndex)
{
    void *descriptor = gEfxCurrentSequenceResourceTable->descriptors[resourceIndex];
    if (descriptor == 0) return;
    EfxSequenceResource_ClearCommands(descriptor);
    Mem_FreeAny(descriptor);
    gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] = 0;
    gEfxCurrentSequenceResourceTable->count--;
}
