#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 allocatableChannels;
} Snd;

typedef struct {
    u8 pad0[4];
    Snd *f4;
    u8 pad8[0x24];
    u8 f2c;
    u8 pad2d[2];
    u8 f2f;
    u32 commandTag;
    u8 pad34[8];
    u8 playerNo;
} NnsSeqPlayerState;

extern void SND_PrepareSeq(u32 playerNo, u32 sequenceAddress, u32 sequenceOffset, u32 bankDataAddress);
extern void SND_SetTrackAllocatableChannel(u32 a, u32 b, u32 c);
extern void NnsSeqPlayer_InitState(NnsSeqPlayerState *state);
extern u32 SND_GetCurrentCommandTag(void);

void NNSi_SndPlayerStartSeq(u32 seqPlayerAddress, u8 *sequenceData, u32 sequenceOffset, u32 bankDataAddress)
{
    NnsSeqPlayerState *seqPlayer = (NnsSeqPlayerState *)seqPlayerAddress;
    Snd *s = seqPlayer->f4;
    SND_PrepareSeq(seqPlayer->playerNo, (u32)sequenceData, sequenceOffset, bankDataAddress);
    if (s->allocatableChannels != 0) {
        SND_SetTrackAllocatableChannel(seqPlayer->playerNo, 0xffff, s->allocatableChannels);
    }
    NnsSeqPlayer_InitState(seqPlayer);
    seqPlayer->commandTag = SND_GetCurrentCommandTag();
    seqPlayer->f2f = 1;
    seqPlayer->f2c = 1;
}
