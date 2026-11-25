#include "types.h"

typedef struct { u32 count; void *descriptors[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern void EfxCommandResource_Release(void *, s32);

void EfxSequenceResource_ReleaseCommand(s32 resourceIndex, s32 commandIndex)
{
    if (gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] == 0) return;
    EfxCommandResource_Release(gEfxCurrentSequenceResourceTable->descriptors[resourceIndex], commandIndex);
}
