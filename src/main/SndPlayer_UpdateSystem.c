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
extern s32 _s32_div_f(s32, s32);
extern void NNS_SndPlayerSetVolume(void *, s32);
extern void NNS_SndMain(void);

#pragma opt_strength_reduction off
void SndPlayer_UpdateSystem(void)
{
    s32 i;
    i = 0;
    goto cond;
body:
    {
        S *player = &gSndPlayers[i];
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
                NNS_SndPlayerSetVolume(player->sequenceHandle, player->volumeFx12 / 0x1000);
            }
        }
    }
    i++;
cond:
    if (i < 11) goto body;
    NNS_SndMain();
}
