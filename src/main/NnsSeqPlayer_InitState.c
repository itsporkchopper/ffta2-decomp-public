#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u8 fader[0x10];
    u8 pad2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 pad30[4];
    u16 f34;
    u8 pad36[8];
    u16 f3e;
    u8 f40;
    u8 f41;
} NnsSeqPlayerState;

extern void NNSi_SndFaderInit(void *fader);
extern void NNSi_SndFaderSet(void *fader, u32 targetValue, u32 durationFrames);

void NnsSeqPlayer_InitState(NnsSeqPlayerState *state)
{
    state->f2e = 0;
    state->f2d = 0;
    state->f2f = 0;
    state->f34 = 0;
    state->f3e = 0;
    state->f40 = 0x7f;
    state->f41 = 0x7f;
    NNSi_SndFaderInit(state->fader);
    NNSi_SndFaderSet(state->fader, 0x7f00, 1);
}
