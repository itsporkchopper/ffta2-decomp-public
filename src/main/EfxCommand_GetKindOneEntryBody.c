#include "efx_sequence_resource.h"

u32 EfxCommand_GetKindOneEntryBody(EfxCommandEntryPrefix *entry, u32 unusedRelocationAddress)
{
    EfxCommand_GetEntryBody(entry, unusedRelocationAddress);
    return (u32)entry + 0x20;
}
