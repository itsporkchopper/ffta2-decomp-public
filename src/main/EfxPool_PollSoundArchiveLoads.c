#include "efx_pool_entries.h"
#include "efx_resource_group.h"
#include "efx_timed_event.h"

extern char gEfxPoolSumnArchivePollingExclusionMarker[];
extern char gEfxPoolCommonArchivePollingExclusionMarker[];
extern s32 strstr(char *, char *);

#pragma opt_strength_reduction off
u32 EfxPool_PollSoundArchiveLoads(EfxPoolEntry *poolEntry)
{
    u32 sequenceResourceIndex;
    u32 commandResourceIndex;
    EfxSequenceResourceDescriptor *sequenceResource;
    EfxCommandResource *commandResource;
    u32 commandEntryIndex;
    EfxTimedEventRecord *timedEvents;
    u32 timedEventIndex;
    EfxCommandEntryPrefix *commandEntry;
    EfxTimedCommandEntry *timedEntry;
    EfxTimedEventRecord *timedEvent;

    sequenceResourceIndex = 0;
    goto ci;
bi:
    sequenceResource = ((EfxResourceGroup *)poolEntry->resourceGroup)->sequenceTable.descriptors[sequenceResourceIndex];
    if (sequenceResource == 0) goto ni;
    commandResourceIndex = 0;
    goto cj;
bj:
    commandResource = sequenceResource->commandResources[commandResourceIndex];
    if (commandResource == 0) goto nj;
    commandEntryIndex = 0;
    goto ck;
bk:
    commandEntry = commandResource->entries[commandEntryIndex];
    if (commandEntry == 0 || commandEntry->kind != 2) goto nk;
    timedEntry = (EfxTimedCommandEntry *)commandEntry;
    timedEventIndex = 0;
    timedEvents = timedEntry->events;
    goto cm;
bm:
    timedEvent = &timedEvents[timedEventIndex];
    if (timedEvent->opcode != 5) goto nm;
    if (strstr(timedEvent->archiveName, gEfxPoolCommonArchivePollingExclusionMarker) != 0) goto nm;
    if (strstr(timedEvent->archiveName, gEfxPoolSumnArchivePollingExclusionMarker) != 0) goto nm;
    if (timedEvent->archivePlayer != 0 && timedEvent->sequenceNumber != 0) {
        if (SndPlayer_FinishArchiveLoad(timedEvent->archivePlayer) == 0) {
            return 0;
        }
    }
nm:
    timedEventIndex++;
cm:
    if (timedEventIndex < timedEntry->header.eventCount) goto bm;
nk:
    commandEntryIndex++;
ck:
    if (commandEntryIndex < commandResource->header.entryLimit) goto bk;
nj:
    commandResourceIndex++;
cj:
    if (commandResourceIndex < 16) goto bj;
ni:
    sequenceResourceIndex++;
ci:
    if (sequenceResourceIndex < 0x80) goto bi;
    return 1;
}
