#include "types.h"

typedef struct { u32 count; u8 *descriptors[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern void EfxSequenceResource_UpdateLastSelector(void *, s32);

u8 *EfxSequenceResource_BindDescriptor(u8 *source)
{
    u32 resourceIndex = source[1];
    u8 *descriptor = source + 4;
    s32 i = 0;
    descriptor[0] = resourceIndex;
    goto cond;
body:
    ((u32 *)descriptor)[i + 11] = 0;
    i++;
cond:
    if (i < 0x10) goto body;
    gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] = descriptor;
    gEfxCurrentSequenceResourceTable->count++;
    EfxSequenceResource_UpdateLastSelector(descriptor, 0);
    return source + 0x70;
}
