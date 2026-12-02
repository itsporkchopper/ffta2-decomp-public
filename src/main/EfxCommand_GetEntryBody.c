#include "efx_sequence_resource.h"

u32 EfxCommand_GetEntryBody(EfxCommandEntryPrefix *entry, u32 unusedRelocationAddress)
{
    return (u32)entry + sizeof(EfxScheduledCommandEntry);
}
