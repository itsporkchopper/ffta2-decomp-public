#include "efx_sequence_state.h"
#include "efx_timed_event.h"

s32 EfxCommand_ExecuteScheduledEntry(EfxScheduledCommandEntry *entry, EfxCommandContext *command)
{
    switch (entry->prefix.kind) {
    case 0:
    case 1:
        EfxCommand_ActivateScheduledNode((EfxScheduledNodeEntryPrefix *)entry, command);
        return 1;
    case 2:
#ifdef __MWERKS__
        return EfxCommand_ExecuteTimedEvents((EfxTimedCommandEntry *)entry, command->serial,
            command->previousPlaybackTick, command->playbackTimeFx12);
#else
        return EfxCommand_ExecuteTimedEvents((EfxTimedCommandEntry *)entry, command->serial,
            command->previousPlaybackTick, command->playbackTimeFx12, 0);
#endif
    default:
        return 1;
    }
}
