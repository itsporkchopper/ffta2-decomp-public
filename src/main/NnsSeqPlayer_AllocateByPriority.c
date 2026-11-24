#include "types.h"
typedef struct Ch { u8 pad[0x3d]; u8 f3d; } Ch;
extern u8 gNnsSequenceFreeList[];
extern u8 gNnsSequencePriorityList[];
extern Ch *NNS_FndGetNextListObject(void *l, Ch *c);
extern void NNS_FndRemoveListObject(void *l, Ch *c);
extern void NnsSeqPlayer_InsertPriorityList(Ch *c);
extern void NnsSeqPlayer_ForceStopSequence(Ch *c);
Ch *NnsSeqPlayer_AllocateByPriority(s32 pri)
{
    Ch *c = NNS_FndGetNextListObject(gNnsSequenceFreeList, 0);
    if (c == 0) {
        c = NNS_FndGetNextListObject(gNnsSequencePriorityList, 0);
        if (pri < c->f3d) return 0;
        NnsSeqPlayer_ForceStopSequence(c);
    }
    NNS_FndRemoveListObject(gNnsSequenceFreeList, c);
    c->f3d = pri;
    NnsSeqPlayer_InsertPriorityList(c);
    return c;
}
