#include "nns_archive_stream_players.h"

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
