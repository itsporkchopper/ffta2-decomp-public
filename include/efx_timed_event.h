#ifndef FFTA2_EFX_TIMED_EVENT_H
#define FFTA2_EFX_TIMED_EVENT_H

#include "efx_sequence_resource.h"
#include "snd_player.h"

typedef struct {
    EfxScheduledCommandEntry schedule;
    u8 eventCount, eventSlotCount;
    u16 reserved;
} EfxTimedCommandEntryHeader;
SYSTEM_DATA_ASSERT_SIZE(EfxTimedCommandEntryHeader, 0x14);

/* Kind 2 command entry record. The opcode determines which fields are read. */
typedef struct EfxTimedEventRecord {
    u8 opcode;
    u8 unk_01;
    u16 triggerTick;
    u32 argument;
    u32 argument2;
    u8 unk_0c[6];
    char archiveName[0x18];
    u8 sequenceNumber;
    u8 unk_2b;
    SndPlayer *archivePlayer;
    union {
        u8 flags; /* Exactly 1 restricts the event to the last attachment. */
        struct {
            u8 reservedVolumeFlag : 1;
            u8 volumeCutPercent : 7;
        };
    };
    u8 unk_31[3];
} EfxTimedEventRecord;

SYSTEM_DATA_ASSERT_SIZE(EfxTimedEventRecord, 0x34);

typedef struct {
    EfxTimedCommandEntryHeader header;
    EfxTimedEventRecord events[];
} EfxTimedCommandEntry;
SYSTEM_DATA_ASSERT_SIZE(EfxTimedCommandEntry, 0x14);

/* The native callers pass the contents ARM9 leaves in r5 for the callback. */
#ifdef __MWERKS__
s32 EfxCommand_ExecuteTimedEvents(EfxTimedCommandEntry *commandEntry, s32 serial,
    s32 previousPlaybackTick, s32 playbackTimeFx12);
#else
s32 EfxCommand_ExecuteTimedEvents(EfxTimedCommandEntry *commandEntry, s32 serial,
    s32 previousPlaybackTick, s32 playbackTimeFx12, s32 initialCursor);
#endif
void EfxAudio_PlaySoundEvent(void *unused, EfxTimedEventRecord *event, s32 unusedSerial,
    s32 unusedPreviousPlaybackTick, s32 unusedPlaybackTimeFx12);

#endif
