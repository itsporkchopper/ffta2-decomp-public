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
} S;

extern S gSndPlayers[];

extern void SndPlayer_Stop(S *);
extern void NNS_SndHandleReleaseSeq(void *);
extern void SndPlayer_StopOwnedSequences(S *);
extern s32 SND_RecvCommandReply(u32);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);
extern void FileEntry_Close(u32);
extern void Mem_Free(u32);

#pragma opt_strength_reduction off
void SndPlayer_UnloadArchive(S *player)
{
    u32 r;
    s32 reservedSlotOffset;
    SndPlayer_Stop(player);
    NNS_SndHandleReleaseSeq(player->sequenceHandle);
    SndPlayer_StopOwnedSequences(player);
    r = 0;
    while (SND_RecvCommandReply(r) != 0) {
    }
    r = SND_GetCurrentCommandTag();
    SND_FlushCommand(2);
    SND_WaitForCommandProc(r);
    if (player->loadFileEntry != 0) {
        FileEntry_Close(player->loadFileEntry);
        player->loadFileEntry = 0;
    }
    reservedSlotOffset = 0;
    goto cond;
body:
    (player + reservedSlotOffset)->active = 0;
    reservedSlotOffset++;
cond:
    if (reservedSlotOffset < player->reservedSlotCount) goto body;
    if (player->ownsArchiveData == 0) {
        return;
    }
    Mem_Free(player->archiveData);
    player->archiveData = 0;
    player->ownsArchiveData = 0;
}
