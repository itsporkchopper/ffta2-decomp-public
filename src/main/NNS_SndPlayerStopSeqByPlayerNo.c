#include "types.h"

typedef struct {
    u8 pad0[4];
    void *player;
    u8 pad8[0x24];
    u8 active;
    u8 pad2d[0x17];
} SequenceSlot;

typedef struct {
    u8 pad[0x24];
} PlayerEntry;

extern PlayerEntry gNnsPlayers[];
extern SequenceSlot gNnsSequencePlayers[];
extern void NNSi_SndPlayerStopSeq(SequenceSlot *seqPlayer, u32 flag);

void NNS_SndPlayerStopSeqByPlayerNo(u32 playerIndex, u32 stopFlag)
{
    s32 i;
    SequenceSlot *sequenceSlot;
    PlayerEntry *player = &gNnsPlayers[playerIndex];
    sequenceSlot = gNnsSequencePlayers;
    for (i = 0; i < 16; i++, sequenceSlot++) {
        if (sequenceSlot->active != 0 && sequenceSlot->player == player) {
            NNSi_SndPlayerStopSeq(sequenceSlot, stopFlag);
        }
    }
}
