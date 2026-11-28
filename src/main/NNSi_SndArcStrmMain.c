#include "types.h"

typedef struct NnsArchiveStreamPlayerAccessView {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 activeFlag : 1;
    s32 playFlag : 1;
    s32 startFlag : 1;
    s32 fadeOutFlag : 1;
    s32 finishCounter;
    s32 prepareFlag;
    u32 w11c;
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 initialVolume;
    s32 externalVolume;
    s32 cachedVolume;
    u8 pad160[8];
    void (*fn168)(struct NnsArchiveStreamPlayerAccessView *);
    u32 w16c;
    void (*fn170)(struct NnsArchiveStreamPlayerAccessView *);
} NnsArchiveStreamPlayerAccessView;


extern NnsArchiveStreamPlayerAccessView gNnsArchiveStreamPlayers[];
extern const s16 SNDi_DecibelTable[];
extern void NnsArcStream_ForceStop(NnsArchiveStreamPlayerAccessView *player);
extern void NNS_SndStrmStart(NnsArchiveStreamPlayerAccessView *stream);
extern void NNS_SndStrmSetVolume(NnsArchiveStreamPlayerAccessView *stream, s32 volume);
extern void NNSi_SndFaderUpdate(void *fader);
extern s32 NNSi_SndFaderGet(void *fader);
extern s32 NNSi_SndFaderIsFinished(void *fader);


void NNSi_SndArcStrmMain(void)
{
    const s16 *volumeAdjustmentTable;
    s32 playerIndex;
    s32 combinedVolumeAdjustment;
    s32 fadeVolumeIndex;
    s32 fadeVolumeAdjustment;
    NnsArchiveStreamPlayerAccessView *player;
    player = gNnsArchiveStreamPlayers;
    volumeAdjustmentTable = SNDi_DecibelTable;
    for (playerIndex = 0; playerIndex < 4; playerIndex++, player++) {
        if (!player->activeFlag) {
            continue;
        }
        if (player->finishCounter == 0) {
            NnsArcStream_ForceStop(player);
            continue;
        }
        if (player->startFlag && player->prepareFlag != 0) {
            NNS_SndStrmStart(player);
            player->playFlag = 1;
            player->startFlag = 0;
        }
        if (!player->playFlag) {
            continue;
        }
        NNSi_SndFaderUpdate(player->sub);
        combinedVolumeAdjustment = volumeAdjustmentTable[player->initialVolume];
        fadeVolumeIndex = NNSi_SndFaderGet(player->sub) >> 8;
        fadeVolumeAdjustment = volumeAdjustmentTable[fadeVolumeIndex];
        combinedVolumeAdjustment = volumeAdjustmentTable[player->externalVolume] + (fadeVolumeAdjustment + combinedVolumeAdjustment);
        if (combinedVolumeAdjustment != player->cachedVolume) {
            NNS_SndStrmSetVolume(player, combinedVolumeAdjustment);
            player->cachedVolume = combinedVolumeAdjustment;
        }
        if (!player->fadeOutFlag) {
            continue;
        }
        if (NNSi_SndFaderIsFinished(player->sub) != 0) {
            NnsArcStream_ForceStop(player);
        }
    }
}
