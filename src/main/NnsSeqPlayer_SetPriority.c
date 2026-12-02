#include "types.h"
typedef struct NnsSeqPlayerState { u8 pad0[4]; u8 *playerList; u8 pad[0x35]; u8 priority; } NnsSeqPlayerState;
extern u8 gNnsSequencePriorityList[];
extern void NNS_FndRemoveListObject(void *list, void *obj);
extern void NnsSeqPlayer_InsertPlayerList(void *list, void *c);
extern void NnsSeqPlayer_InsertPriorityList(NnsSeqPlayerState *c);
void NnsSeqPlayer_SetPriority(NnsSeqPlayerState *state, u8 priority)
{
    u8 *playerList = state->playerList;
    if (playerList != 0) {
        NNS_FndRemoveListObject(playerList, state);
        state->playerList = 0;
    }
    NNS_FndRemoveListObject(gNnsSequencePriorityList, state);
    state->priority = priority;
    if (playerList != 0) {
        NnsSeqPlayer_InsertPlayerList(playerList, state);
    }
    NnsSeqPlayer_InsertPriorityList(state);
}
