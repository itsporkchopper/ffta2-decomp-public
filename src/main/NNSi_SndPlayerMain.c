#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad8[0x14];
    u8 fader[0x10];
    u8 state;
    u8 commandFinished;
    u8 f2e;
    u8 startPending;
    u32 commandTag;
    u8 pad34[8];
    u8 playerNo;
    u8 f3d;
    s16 appliedVolume;
    u8 f40;
    u8 f41;
} Ch;

extern u8 gNnsSequencePriorityList[];
extern const s16 SNDi_DecibelTable[];
extern u32 SND_GetPlayerStatus(void);
extern Ch *NNS_FndGetNextListObject(void *list, Ch *prev);
extern u32 SND_IsFinishedCommandTag(u32 n);
extern void NnsSeqPlayer_ReleaseState(Ch *state);
extern void NNSi_SndFaderUpdate(void *fader);
extern s32 NNSi_SndFaderGet(void *fader);
extern void SND_SetPlayerVolume(u32 playerId, s32 volume);
extern u32 NNSi_SndFaderIsFinished(void *fader);
extern void NnsSeqPlayer_ForceStopSequence(Ch *c);
extern void SND_StartPreparedSeq(u32 playerNo);

void NNSi_SndPlayerMain(void)
{
    u32 playerStatusMask;
    Ch *seqPlayer;
    Ch *nextSeqPlayer;
    s32 volume;
    s32 minVolume = -0x8000;

    playerStatusMask = SND_GetPlayerStatus();
    seqPlayer = NNS_FndGetNextListObject(gNnsSequencePriorityList, 0);
    if (seqPlayer == 0) {
        return;
    }
    do {
        nextSeqPlayer = NNS_FndGetNextListObject(gNnsSequencePriorityList, seqPlayer);
        if (seqPlayer->commandFinished == 0) {
            if (SND_IsFinishedCommandTag(seqPlayer->commandTag) != 0) {
                seqPlayer->commandFinished = 1;
            }
        }
        if (seqPlayer->commandFinished != 0 && !(playerStatusMask & (1 << seqPlayer->playerNo))) {
            NnsSeqPlayer_ReleaseState(seqPlayer);
        } else {
            s32 b, d, a, faderValue;
            NNSi_SndFaderUpdate(seqPlayer->fader);
            b = SNDi_DecibelTable[seqPlayer->f41];
            d = SNDi_DecibelTable[seqPlayer->f40];
            a = SNDi_DecibelTable[seqPlayer->f4[0x20]];
            faderValue = NNSi_SndFaderGet(seqPlayer->fader);
            volume = SNDi_DecibelTable[faderValue >> 8] + (a + (d + b));
            if (volume < minVolume) {
                volume = minVolume;
            } else if (volume > 0x7fff) {
                volume = 0x7fff;
            }
            if (volume != seqPlayer->appliedVolume) {
                SND_SetPlayerVolume(seqPlayer->playerNo, volume);
                seqPlayer->appliedVolume = volume;
            }
            if (seqPlayer->state == 2) {
                if (NNSi_SndFaderIsFinished(seqPlayer->fader) != 0) {
                    NnsSeqPlayer_ForceStopSequence(seqPlayer);
                }
            }
            if (seqPlayer->startPending != 0) {
                SND_StartPreparedSeq(seqPlayer->playerNo);
                seqPlayer->startPending = 0;
            }
        }
        seqPlayer = nextSeqPlayer;
    } while (nextSeqPlayer != 0);
}
