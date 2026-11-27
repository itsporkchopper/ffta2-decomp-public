#include "types.h"

typedef struct {
    u8 eventOpcode;
    u8 pad1[0x11];
    char archiveNameStart[1];
    u8 pad13[0x17];
    u8 sequenceNumber;
    u8 pad2b;
    u32 archivePlayerAddress;
    u32 pad30[1];
} EfxPoolArchivePollingTimedEventView;

typedef struct {
    u8 pad0;
    u8 entryKind;
    u8 pad2[0xe];
    u8 timedEventCount;
    u8 pad11[3];
    EfxPoolArchivePollingTimedEventView timedEvents[1];
} EfxPoolArchivePollingCommandEntryView;

typedef struct {
    u8 pad0[3];
    u8 commandEntryCount;
    u8 pad4[0x10];
    EfxPoolArchivePollingCommandEntryView *commandEntries[1];
} EfxPoolArchivePollingCommandResourceView;

typedef struct {
    u8 pad0[0x2c];
    EfxPoolArchivePollingCommandResourceView *commandResources[16];
} EfxPoolArchivePollingSequenceResourceView;

typedef struct {
    u8 pad0[0x20];
    EfxPoolArchivePollingSequenceResourceView *sequenceResources[0x80];
} EfxPoolArchivePollingResourceGroupView;

typedef struct {
    u32 pad0;
    EfxPoolArchivePollingResourceGroupView *resourceGroup;
} EfxPoolArchivePollingEntryPrefix;

extern char gEfxPoolSumnArchivePollingExclusionMarker[];
extern char gEfxPoolCommonArchivePollingExclusionMarker[];
extern s32 strstr(char *, char *);
extern s32 SndPlayer_FinishArchiveLoad(u32);

#pragma opt_strength_reduction off
u32 EfxPool_PollSoundArchiveLoads(EfxPoolArchivePollingEntryPrefix *poolEntry)
{
    u32 sequenceResourceIndex;
    u32 commandResourceIndex;
    EfxPoolArchivePollingSequenceResourceView *sequenceResource;
    EfxPoolArchivePollingCommandResourceView *commandResource;
    u32 commandEntryIndex;
    EfxPoolArchivePollingTimedEventView *timedEvents;
    u32 timedEventIndex;
    EfxPoolArchivePollingCommandEntryView *commandEntry;
    EfxPoolArchivePollingTimedEventView *timedEvent;

    sequenceResourceIndex = 0;
    goto ci;
bi:
    sequenceResource = poolEntry->resourceGroup->sequenceResources[sequenceResourceIndex];
    if (sequenceResource == 0) goto ni;
    commandResourceIndex = 0;
    goto cj;
bj:
    commandResource = sequenceResource->commandResources[commandResourceIndex];
    if (commandResource == 0) goto nj;
    commandEntryIndex = 0;
    goto ck;
bk:
    commandEntry = commandResource->commandEntries[commandEntryIndex];
    if (commandEntry == 0 || commandEntry->entryKind != 2) goto nk;
    timedEventIndex = 0;
    timedEvents = commandEntry->timedEvents;
    goto cm;
bm:
    timedEvent = &timedEvents[timedEventIndex];
    if (timedEvent->eventOpcode != 5) goto nm;
    if (strstr(timedEvent->archiveNameStart, gEfxPoolCommonArchivePollingExclusionMarker) != 0) goto nm;
    if (strstr(timedEvent->archiveNameStart, gEfxPoolSumnArchivePollingExclusionMarker) != 0) goto nm;
    if (timedEvent->archivePlayerAddress != 0 && timedEvent->sequenceNumber != 0) {
        if (SndPlayer_FinishArchiveLoad(timedEvent->archivePlayerAddress) == 0) {
            return 0;
        }
    }
nm:
    timedEventIndex++;
cm:
    if (timedEventIndex < commandEntry->timedEventCount) goto bm;
nk:
    commandEntryIndex++;
ck:
    if (commandEntryIndex < commandResource->commandEntryCount) goto bk;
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
