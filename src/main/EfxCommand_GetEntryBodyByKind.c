#include "efx_sequence_resource.h"

u32 EfxCommand_GetEntryBodyByKind(EfxCommandEntryPrefix *entry, u32 relocationAddress)
{
    switch (entry->kind) {
    case 0:
        return EfxCommand_GetEntryBody(entry, relocationAddress);
    case 1:
        return EfxCommand_GetKindOneEntryBody(entry, relocationAddress);
    case 2:
        return EfxCommand_GetTimedEventEntryBody(entry, relocationAddress);
    }
    return (u32)entry;
}
