#include "types.h"

typedef struct { u8 pad[2]; u8 auxDataBytes; } Q;
extern Q *EfxSequenceResource_GetOrCreateCommand(s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);

u8 *EfxSequenceResource_CopyCommandHeader(u8 *source, s32 sourceBytes)
{
    Q *commandResource = EfxSequenceResource_GetOrCreateCommand(source[0], source[1]);
    if (commandResource == 0) return 0;
    MI_CpuCopy8(source + 4, commandResource, 4);
    MI_CpuCopy8(source + 8, (u8 *)commandResource + 4, commandResource->auxDataBytes);
    return source + sourceBytes;
}
