#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u8 fader[0x10];
    u8 state;
} Ch;

extern void NnsSeqPlayer_ForceStopSequence(Ch *c);
extern void NNSi_SndFaderSet(void *fader, u32 targetValue, u32 durationFrames);
extern void NnsSeqPlayer_SetPriority(Ch *c, u32 pri);

void NNSi_SndPlayerStopSeq(Ch *seqPlayer, u32 fadeFrames)
{
    if (seqPlayer == 0 || seqPlayer->state == 0) {
        return;
    }
    if (fadeFrames == 0) {
        NnsSeqPlayer_ForceStopSequence(seqPlayer);
        return;
    }
    NNSi_SndFaderSet(seqPlayer->fader, 0, fadeFrames);
    NnsSeqPlayer_SetPriority(seqPlayer, 0);
    seqPlayer->state = 2;
}
