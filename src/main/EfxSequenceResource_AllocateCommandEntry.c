#include "types.h"

extern void *EfxSequenceResource_GetOrCreateCommand(s32, s32);
extern u32 EfxCommandResource_AllocateEntry(void *, s32, s32, s32);

u32 EfxSequenceResource_AllocateCommandEntry(s32 resourceIndex, s32 commandIndex, s32 entryIndex, s32 entryType, s32 sizeBytes)
{
    void *commandResource = EfxSequenceResource_GetOrCreateCommand(resourceIndex, commandIndex);
    if (commandResource == 0) return 0;
    return EfxCommandResource_AllocateEntry(commandResource, entryIndex, entryType, sizeBytes);
}
