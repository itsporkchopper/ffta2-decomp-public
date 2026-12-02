#include "types.h"
typedef struct NnsSeqPlayerState { u8 pad[0x3d]; u8 priority; } NnsSeqPlayerState;
extern u8 gNnsSequencePriorityList[];
extern NnsSeqPlayerState *NNS_FndGetNextListObject(void *list, NnsSeqPlayerState *obj);
extern void NNS_FndInsertListObject(void *list, NnsSeqPlayerState *target, NnsSeqPlayerState *obj);
void NnsSeqPlayer_InsertPriorityList(NnsSeqPlayerState *state)
{
    NnsSeqPlayerState *cursor = NNS_FndGetNextListObject(gNnsSequencePriorityList, 0);
    while (cursor != 0) {
        if (state->priority < cursor->priority) break;
        cursor = NNS_FndGetNextListObject(gNnsSequencePriorityList, cursor);
    }
    NNS_FndInsertListObject(gNnsSequencePriorityList, cursor, state);
}
