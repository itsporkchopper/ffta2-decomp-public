#include "types.h"
typedef struct NnsSeqPlayerState { u8 pad[0x8]; u32 heap; u32 *fc; s32 playerIndex; } NnsSeqPlayerState;
extern u8 gNnsPlayers[];
extern void NNS_SndHeapDestroy(u32 heap);
extern void NNS_FndRemoveListObject(void *list, void *obj);
void NnsSeqPlayer_DisposeHeap(NnsSeqPlayerState *state)
{
    if (state->heap == 0) return;
    NNS_SndHeapDestroy(state->heap);
    if (state->fc != 0) {
        state->fc[2] = 0;
        return;
    }
    NNS_FndRemoveListObject(gNnsPlayers + state->playerIndex * 0x24 + 0xc, state);
}
