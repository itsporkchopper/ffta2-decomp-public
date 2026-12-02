#include "efx_timed_event.h"

u32 EfxCommand_GetTimedEventEntryBody(EfxCommandEntryPrefix *entry, u32 unusedRelocationAddress)
{
    EfxTimedCommandEntryHeader *timedEntry = (EfxTimedCommandEntryHeader *)entry;
    s32 bodyOffset;

    EfxCommand_GetEntryBody(entry, unusedRelocationAddress);
    bodyOffset = (timedEntry->eventSlotCount - 3) * (s32)sizeof(EfxTimedEventRecord) + 0x354;
    return (u32)entry + bodyOffset;
}
