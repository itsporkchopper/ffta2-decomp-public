#include "efx_sequence_resource.h"

EfxCommandEntryPrefix *EfxSequenceResource_AllocateCommandEntry(s32 resourceIndex, s32 commandIndex,
    s32 entryIndex, s32 entryKind, s32 sizeBytes)
{
    EfxCommandResource *commandResource = EfxSequenceResource_GetOrCreateCommand(resourceIndex, commandIndex);
    if (commandResource == 0) return 0;
    return EfxCommandResource_AllocateEntry(commandResource, entryIndex, entryKind, sizeBytes);
}
