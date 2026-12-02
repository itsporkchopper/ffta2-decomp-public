#include "snd_player.h"

extern void MI_CpuFill8(void *, u32, u32);
extern void NNS_SndInit(void);
extern u32 Mem_AllocFromHeap(u32, s32, u32, s32);
extern void Mem_Free(u32);
extern s32 _s32_div_f(s32, s32);
extern void NNS_SndMain(void);
extern void NNS_SndPlayerSetVolume(u8 **, u32);
extern void NNS_SndHandleInit(u32 *);
extern void NNS_SndHandleReleaseSeq(u32 **);
extern void NNS_SndPlayerStopSeqByPlayerNo(u32, u32);
extern u32 NNS_SndArcSetCurrent(u32);
extern u32 NNS_SndArcGetSeqCount(void);
extern u32 NNS_SndArcGetSeqArcParam(u32, u32);
extern u32 NNS_SndArcPlayerStartSeq(u32, u32);
extern u32 NNS_SndArcPlayerStartSeqArcEx(u32, s32, s32, s32, u32, u32);
extern void NNS_SndArcInitOnMemory(void *, u32);
extern u32 NNS_SndArcPlayerSetup(u32);
extern struct N *SND_RecvCommandReply(u32);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);
extern void *FileEntry_Open(u32);
extern FileEntrySlot *FileEntry_OpenPacked(u8 *, u32, s32, u32);
extern u32 FileEntry_GetSize(FileEntrySlot *);
extern u32 FileEntry_IsDone(FileEntrySlot *);
extern void FileEntry_StartRead(FileEntrySlot *, u32, u32);
extern void FileEntry_Close(FileEntrySlot *);

SndPlayer gSndPlayers[11];
u8 *gSndArchiveBuffer;
s32 gSndSequencePlayerOwners[0x20];
s32 gSndSequencePlayerCursor;

void SndPlayer_InitSystem(void)
{
    s32 i;
    u8 *archiveBuffer;
    MI_CpuFill8(gSndPlayers, 0, 0x86c);
    i = 0;
    goto cond;
body:
    gSndSequencePlayerOwners[i] = -1;
    i++;
cond:
    if (i < 0x20) goto body;
    NNS_SndInit();
    archiveBuffer = (u8 *)Mem_AllocFromHeap(1, 0x59800, 1, 1);
    gSndArchiveBuffer = archiveBuffer;
    gSndPlayers[0].archiveData = archiveBuffer;
    gSndPlayers[0].archiveCapacity = 0x7800;
    gSndPlayers[1].archiveData = archiveBuffer + 0x7800;
    gSndPlayers[1].archiveCapacity = 0x34000;
    gSndPlayers[2].archiveData = archiveBuffer + 0x3b800;
    gSndPlayers[2].archiveCapacity = 0x7800;
    gSndPlayers[3].archiveData = archiveBuffer + 0x43000;
    gSndPlayers[3].archiveCapacity = 0x7800;
    gSndPlayers[4].archiveData = archiveBuffer + 0x4a800;
    gSndPlayers[4].archiveCapacity = 0x7800;
    gSndPlayers[5].archiveData = archiveBuffer + 0x52000;
    gSndPlayers[5].archiveCapacity = 0x7800;
    gSndPlayers[6].archiveData = 0;
    gSndPlayers[6].archiveCapacity = 0x41800;
    gSndPlayers[6].preferDirectSequence = 1;
    gSndPlayers[8].archiveData = 0;
    gSndPlayers[8].archiveCapacity = 0x4b000;
    gSndPlayers[8].preferDirectSequence = 1;
    gSndPlayers[7].archiveData = archiveBuffer;
    gSndPlayers[7].archiveCapacity = 0x59800;
    gSndPlayers[9].archiveData = archiveBuffer;
    gSndPlayers[9].archiveCapacity = 0x59800;
    gSndPlayers[9].preferDirectSequence = 1;
    gSndPlayers[10].archiveData = 0;
    gSndPlayers[10].archiveCapacity = 0;
}

#pragma push
#pragma opt_strength_reduction off
void SndPlayer_UpdateSystem(void)
{
    s32 playerIndex;
    playerIndex = 0;
    goto cond;
body:
    {
        SndPlayer *player = &gSndPlayers[playerIndex];
        if (player->active) {
            if (player->fadeStepsRemaining > 0) {
                s32 stepsRemaining = player->fadeStepsRemaining - 1;
                player->fadeStepsRemaining = stepsRemaining;
                if (stepsRemaining <= 0) {
                    player->volumeFx12 = player->fadeTargetVolumeFx12;
                } else {
                    s32 startVolumeFx12 = player->fadeStartVolumeFx12;
                    player->volumeFx12 = startVolumeFx12 + _s32_div_f((player->fadeStepCount - stepsRemaining) * (player->fadeTargetVolumeFx12 - startVolumeFx12), player->fadeStepCount);
                }
            }
            if (player->appliedVolumeFx12 != player->volumeFx12) {
                player->appliedVolumeFx12 = player->volumeFx12;
                NNS_SndPlayerSetVolume(&player->sequenceHandle, player->volumeFx12 / 0x1000);
            }
        }
    }
    playerIndex++;
cond:
    if (playerIndex < 11) goto body;
    NNS_SndMain();
}
#pragma pop

SndPlayer *SndPlayer_ResetVolume(s32 slotIndex)
{
    SndPlayer *player = &gSndPlayers[slotIndex];
    player->volumeFx12 = 0x7f000;
    player->fadeStepsRemaining = 0;
    player->appliedVolumeFx12 = 0;
    return player;
}

#pragma push
#pragma opt_strength_reduction off
SndPlayer *SndPlayer_LoadFileEntry(FileEntrySlot *fileEntry, u32 slotIndex)
{
    SndPlayer *player;
    s32 archiveSize;
    s32 reservedSlotOffset;
    player = SndPlayer_ResetVolume(slotIndex);
    player->slotIndex = slotIndex;
    player->loadFileEntry = fileEntry;
    archiveSize = FileEntry_GetSize(fileEntry);
    switch (slotIndex) {
    case 0:
    case 1:
    case 6:
    case 8:
        player->reservedSlotCount = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        player->reservedSlotCount = (archiveSize + 0x77ff) / 0x7800;
        break;
    case 7:
    case 9:
        player->reservedSlotCount = 1;
        break;
    }
    player->ownsArchiveData = 0;
    if (slotIndex == 6) {
        player->archiveData = (u8 *)Mem_AllocFromHeap(5, 0x41800, 1, 0);
        player->ownsArchiveData = 1;
    }
    if (slotIndex == 8) {
        player->archiveData = (u8 *)Mem_AllocFromHeap(5, 0x4b000, 1, 0);
        player->ownsArchiveData = 1;
    }
    FileEntry_StartRead(player->loadFileEntry, (u32)player->archiveData, archiveSize);
    NNS_SndHandleInit((u32 *)&player->sequenceHandle);
    reservedSlotOffset = 0;
    goto cond;
body:
    (player + reservedSlotOffset)->active = 1;
    reservedSlotOffset++;
cond:
    if (reservedSlotOffset < player->reservedSlotCount) goto body;
    return player;
}
#pragma pop

SndPlayer *SndPlayer_LoadArchive(u32 archivePath, u32 slotIndex)
{
    FileEntrySlot *fileEntry = FileEntry_Open(archivePath);
    if (FileEntry_GetSize(fileEntry) == 0) {
        FileEntry_Close(fileEntry);
        return 0;
    }
    return SndPlayer_LoadFileEntry(fileEntry, slotIndex);
}

SndPlayer *SndPlayer_LoadPackedArchive(u32 archiveIndex, u32 archivePath, u32 entryId, u32 slotIndex)
{
    FileEntrySlot *fileEntry = FileEntry_OpenPacked((u8 *)archiveIndex, archivePath, entryId, 1);
    if (FileEntry_GetSize(fileEntry) == 0) {
        FileEntry_Close(fileEntry);
        return 0;
    }
    return SndPlayer_LoadFileEntry(fileEntry, slotIndex);
}

s32 SndPlayer_FinishArchiveLoad(SndPlayer *player)
{
    if (player->loadFileEntry == 0) {
        return 1;
    }
    if (FileEntry_IsDone(player->loadFileEntry) != 1) {
        return 0;
    }
    FileEntry_Close(player->loadFileEntry);
    player->loadFileEntry = 0;
    NNS_SndArcInitOnMemory(player->archiveState, (u32)player->archiveData);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit((u32 *)&player->sequenceHandle);
    return 1;
}

s32 SndPlayer_SelectSequencePlayer(SndPlayer *player, u32 sequenceIndex)
{
    const u8 *sequenceInfo = (const u8 *)NNS_SndArcGetSeqArcParam(0, sequenceIndex);
    u32 defaultSequencePlayer;
    s32 playerCursor;
    if (sequenceInfo == 0) {
        return -1;
    }
    defaultSequencePlayer = sequenceInfo[5];
    if (defaultSequencePlayer >= 0x10) {
        gSndSequencePlayerOwners[defaultSequencePlayer] = player->slotIndex;
        return -1;
    }
    playerCursor = gSndSequencePlayerCursor + 1;
    playerCursor = playerCursor % 15;
    gSndSequencePlayerCursor = playerCursor;
    gSndSequencePlayerOwners[playerCursor + 1] = player->slotIndex;
    return playerCursor + 1;
}

void SndPlayer_StopOwnedSequences(SndPlayer *player)
{
    s32 sequencePlayerIndex = 1;
    goto cond;
body:
    if (player->slotIndex == gSndSequencePlayerOwners[sequencePlayerIndex]) {
        NNS_SndPlayerStopSeqByPlayerNo(sequencePlayerIndex, 0);
        gSndSequencePlayerOwners[sequencePlayerIndex] = -1;
    }
    sequencePlayerIndex++;
cond:
    if (sequencePlayerIndex < 0x20) goto body;
}

#pragma push
#pragma opt_strength_reduction off
void SndPlayer_UnloadArchive(SndPlayer *player)
{
    u32 r;
    s32 reservedSlotOffset;
    SndPlayer_Stop(player);
    NNS_SndHandleReleaseSeq((u32 **)&player->sequenceHandle);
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
    Mem_Free((u32)player->archiveData);
    player->archiveData = 0;
    player->ownsArchiveData = 0;
}
#pragma pop

void SndPlayer_Start(SndPlayer *player, u32 sequenceId)
{
    NNS_SndArcSetCurrent((u32)player->archiveState);
    if (player->preferDirectSequence && NNS_SndArcGetSeqCount() != 0) {
        NNS_SndArcPlayerStartSeq((u32)&player->sequenceHandle, sequenceId);
    } else {
        NNS_SndArcPlayerStartSeqArcEx((u32)&player->sequenceHandle, SndPlayer_SelectSequencePlayer(player, sequenceId), -1, -1, 0, sequenceId);
    }
    NNS_SndPlayerSetVolume(&player->sequenceHandle, player->volumeFx12 / 0x1000);
}

#pragma push
#pragma opt_strength_reduction off
SndPlayer *SndPlayer_LoadArchiveAuto(u32 archivePath)
{
    s32 freeSlotOffset = 0;
    goto cond;
body:
    if (gSndPlayers[freeSlotOffset + 2].active == 0) {
        goto out;
    }
    freeSlotOffset++;
cond:
    if (freeSlotOffset < 4) goto body;
out:
    return SndPlayer_LoadArchive(archivePath, freeSlotOffset + 2);
}
#pragma pop
