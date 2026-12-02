#include "types.h"
typedef struct NnsSeqPlayerState { u8 pad[0x3d]; u8 priority; } NnsSeqPlayerState;
extern u8 gNnsSequenceFreeList[];
extern u8 gNnsSequencePriorityList[];
extern NnsSeqPlayerState *NNS_FndGetNextListObject(void *list, NnsSeqPlayerState *obj);
extern void NNS_FndRemoveListObject(void *list, NnsSeqPlayerState *obj);
extern void NnsSeqPlayer_InsertPriorityList(NnsSeqPlayerState *c);
extern void NnsSeqPlayer_ForceStopSequence(NnsSeqPlayerState *c);
NnsSeqPlayerState *NnsSeqPlayer_AllocateByPriority(s32 priority)
{
    NnsSeqPlayerState *state = NNS_FndGetNextListObject(gNnsSequenceFreeList, 0);
    if (state == 0) {
        state = NNS_FndGetNextListObject(gNnsSequencePriorityList, 0);
        if (priority < state->priority) return 0;
        NnsSeqPlayer_ForceStopSequence(state);
    }
    NNS_FndRemoveListObject(gNnsSequenceFreeList, state);
    state->priority = priority;
    NnsSeqPlayer_InsertPriorityList(state);
    return state;
}
