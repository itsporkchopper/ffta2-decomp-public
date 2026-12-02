#include "types.h"

typedef struct {
    u8 pad0[4];
    void *playerList;
    u8 pad8[0x35];
    u8 priority;
} NnsSeqPlayerState;

extern NnsSeqPlayerState *NNS_FndGetNextListObject(void *list, NnsSeqPlayerState *prev);
extern void NNS_FndInsertListObject(void *list, NnsSeqPlayerState *target, NnsSeqPlayerState *n);

void NnsSeqPlayer_InsertPlayerList(void *list, NnsSeqPlayerState *state)
{
    NnsSeqPlayerState *cursor = NNS_FndGetNextListObject(list, 0);
    while (cursor != 0) {
        if (state->priority < cursor->priority) {
            break;
        }
        cursor = NNS_FndGetNextListObject(list, cursor);
    }
    NNS_FndInsertListObject(list, cursor, state);
    state->playerList = list;
}
