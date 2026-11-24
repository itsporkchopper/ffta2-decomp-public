#include "types.h"
typedef struct Ch { u8 pad[0x3d]; u8 f3d; } Ch;
extern u8 gNnsSequencePriorityList[];
extern Ch *NNS_FndGetNextListObject(void *l, Ch *c);
extern void NNS_FndInsertListObject(void *l, Ch *at, Ch *c);
void NnsSeqPlayer_InsertPriorityList(Ch *c)
{
    Ch *p = NNS_FndGetNextListObject(gNnsSequencePriorityList, 0);
    while (p != 0) {
        if (c->f3d < p->f3d) break;
        p = NNS_FndGetNextListObject(gNnsSequencePriorityList, p);
    }
    NNS_FndInsertListObject(gNnsSequencePriorityList, p, c);
}
