#include "types.h"
typedef struct Ch { u8 pad0[4]; u8 *f4; u8 pad[0x35]; u8 f3d; } Ch;
extern u8 gNnsSequencePriorityList[];
extern void NNS_FndRemoveListObject(void *l, void *c);
extern void NnsSeqPlayer_InsertPlayerList(void *l, void *c);
extern void NnsSeqPlayer_InsertPriorityList(Ch *c);
void NnsSeqPlayer_SetPriority(Ch *c, u8 pri)
{
    u8 *p = c->f4;
    if (p != 0) {
        NNS_FndRemoveListObject(p, c);
        c->f4 = 0;
    }
    NNS_FndRemoveListObject(gNnsSequencePriorityList, c);
    c->f3d = pri;
    if (p != 0) {
        NnsSeqPlayer_InsertPlayerList(p, c);
    }
    NnsSeqPlayer_InsertPriorityList(c);
}
