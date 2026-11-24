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

extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void NNS_SndArcInitOnMemory(S *, u32);
extern void NNS_SndArcPlayerSetup(u32);
extern void NNS_SndHandleInit(void *);

s32 SndPlayer_FinishArchiveLoad(S *player)
{
    if (player->loadFileEntry == 0) {
        return 1;
    }
    if (FileEntry_IsDone(player->loadFileEntry) != 1) {
        return 0;
    }
    FileEntry_Close(player->loadFileEntry);
    player->loadFileEntry = 0;
    NNS_SndArcInitOnMemory(player, player->archiveData);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(player->sequenceHandle);
    return 1;
}
