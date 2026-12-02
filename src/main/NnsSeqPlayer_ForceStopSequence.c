#include "types.h"
typedef struct NnsSeqPlayerState { u8 pad[0x2c]; u8 f2c; u8 pad2[0xf]; u8 sndPlayerId; } NnsSeqPlayerState;
extern void SND_SetPlayerVolume(u32 a, s32 b);
extern void SND_StopSeq(u32 a);
extern void NnsSeqPlayer_ReleaseState(NnsSeqPlayerState *c);
void NnsSeqPlayer_ForceStopSequence(NnsSeqPlayerState *state)
{
    if (state->f2c == 2) {
        SND_SetPlayerVolume(state->sndPlayerId, -0x2d3);
    }
    SND_StopSeq(state->sndPlayerId);
    NnsSeqPlayer_ReleaseState(state);
}
