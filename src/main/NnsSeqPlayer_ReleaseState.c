#include "types.h"
typedef struct NnsSeqPlayerState { u32 *f0; u8 *f4; u8 *f8; u8 pad[0x20]; u8 f2c; } NnsSeqPlayerState;
extern u8 gNnsSequenceFreeList[];
extern u8 gNnsSequencePriorityList[];
extern void NNS_FndRemoveListObject(void *list, void *obj);
extern void NNS_FndAppendListObject(void *list, void *obj);
void NnsSeqPlayer_ReleaseState(NnsSeqPlayerState *state)
{
    u8 *p;
    if (state->f0 != 0) {
        *state->f0 = 0;
        state->f0 = 0;
    }
    p = state->f4;
    NNS_FndRemoveListObject(p, state);
    state->f4 = 0;
    if (state->f8 != 0) {
        NNS_FndAppendListObject(p + 0xc, state->f8);
        *(u32 *)(state->f8 + 0xc) = 0;
        state->f8 = 0;
    }
    NNS_FndRemoveListObject(gNnsSequencePriorityList, state);
    NNS_FndAppendListObject(gNnsSequenceFreeList, state);
    state->f2c = 0;
}
