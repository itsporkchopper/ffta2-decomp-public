#include "types.h"

typedef struct {
    u8 pad0[0x2c];
    u8 f2c;
    u8 pad2d[0xf];
    u8 playerNo;
    u8 pad3d[7];
} Ch;

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
    u8 f20;
    u8 pad21[3];
} E;

extern u8 gNnsSequencePriorityList[];
extern u8 gNnsSequenceFreeList[];
extern Ch gNnsSequencePlayers[];
extern E gNnsPlayers[];
extern void NNS_FndInitList(void *p, u32 n);
extern void NNS_FndAppendListObject(void *list, void *node);

void NNSi_SndPlayerInit(void)
{
    s32 i;
    Ch *seqPlayer;
    E *player;
    NNS_FndInitList(gNnsSequencePriorityList, 0x14);
    NNS_FndInitList(gNnsSequenceFreeList, 0x14);
    seqPlayer = gNnsSequencePlayers;
    for (i = 0; i < 16; i++, seqPlayer++) {
        seqPlayer->f2c = 0;
        seqPlayer->playerNo = i;
        NNS_FndAppendListObject(gNnsSequenceFreeList, seqPlayer);
    }
    player = gNnsPlayers;
    for (i = 0; i < 32; i++, player++) {
        NNS_FndInitList(player, 0xc);
        NNS_FndInitList((u8 *)player + 0xc, 0);
        player->f20 = 0x7f;
        player->f18 = 1;
        player->f1c = 0;
    }
}
