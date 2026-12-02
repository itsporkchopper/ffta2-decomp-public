#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 sequenceHandle[4];
    u32 archiveData;
    u32 archiveCapacity;
    u32 loadFileEntry;
    u32 slotIndex;
    s32 volumeFx12;
    s32 appliedVolumeFx12;
    s32 fadeStepsRemaining;
    s32 fadeStartVolumeFx12;
    s32 fadeTargetVolumeFx12;
    s32 fadeStepCount;
    s32 reservedSlotCount : 4;
    u32 active : 1;
    u32 ownsArchiveData : 1;
    u32 f6 : 1;
} SndPlayerView;

extern SndPlayerView gSndPlayers[];

extern SndPlayerView *SndPlayer_ResetVolume(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern void NNS_SndHandleInit(void *);

SndPlayerView *SndPlayer_CopyArchiveView(u32 destinationSlot, u32 sourceSlot)
{
    SndPlayerView *sourcePlayer = SndPlayer_ResetVolume(sourceSlot);
    SndPlayerView *destinationPlayer;
    MI_CpuFill8(SndPlayer_ResetVolume(destinationSlot), 0, 0xc4);
    destinationPlayer = SndPlayer_ResetVolume(destinationSlot);
    destinationPlayer->reservedSlotCount = 1;
    destinationPlayer->active = 1;
    destinationPlayer->slotIndex = destinationSlot;
    MI_CpuCopy8(sourcePlayer, destinationPlayer, 0x94);
    NNS_SndHandleInit(destinationPlayer->sequenceHandle);
    return destinationPlayer;
}
