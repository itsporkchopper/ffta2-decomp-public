#include "types.h"

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x35];
    u8 priority;
} Ch;

typedef struct {
    u8 pad0[8];
    u16 sequenceCount;
    u8 padA[0xe];
    u32 sequenceLimit;
    u8 pad1c[8];
} E;

extern E gNnsPlayers[];
extern void NNS_SndHandleReleaseSeq(void *p);
extern Ch *NNS_FndGetNextListObject(void *list, void *prev);
extern void NnsSeqPlayer_ForceStopSequence(Ch *c);
extern Ch *NnsSeqPlayer_AllocateByPriority(u32 pri);
extern void NnsSeqPlayer_InsertPlayerList(void *list, Ch *c);

Ch *NNSi_SndPlayerAllocSeqPlayer(Ch **handle, u32 playerIndex, s32 prio)
{
    E *player = &gNnsPlayers[playerIndex];
    Ch *seqPlayer;
    if (*handle != 0) {
        NNS_SndHandleReleaseSeq(handle);
    }
    if (player->sequenceCount >= player->sequenceLimit) {
        seqPlayer = NNS_FndGetNextListObject(player, 0);
        if (seqPlayer == 0) {
            return 0;
        }
        if (prio < seqPlayer->priority) {
            return 0;
        }
        NnsSeqPlayer_ForceStopSequence(seqPlayer);
    }
    seqPlayer = NnsSeqPlayer_AllocateByPriority(prio);
    if (seqPlayer == 0) {
        return 0;
    }
    NnsSeqPlayer_InsertPlayerList(player, seqPlayer);
    *(Ch **)seqPlayer = (Ch *)handle;
    *handle = seqPlayer;
    return seqPlayer;
}
