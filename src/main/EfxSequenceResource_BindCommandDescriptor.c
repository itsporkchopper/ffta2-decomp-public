#include "types.h"

typedef struct { u32 count; u8 *descriptors[128]; } TT;
extern TT *gEfxCurrentSequenceResourceTable;
extern void MI_CpuFill8(void *, s32, s32);

u8 *EfxSequenceResource_BindCommandDescriptor(u8 *source, s32 sourceBytes)
{
    u8 *commandResource = source + 4;
    s32 entryCount;
    *(u8 **)(gEfxCurrentSequenceResourceTable->descriptors[source[0]] + source[1] * 4 + 0x2c) = commandResource;
    entryCount = commandResource[3];
    if (entryCount == 0) entryCount = 0x10;
    MI_CpuFill8(commandResource + 0x14, 0, entryCount * 4);
    return source + sourceBytes;
}
