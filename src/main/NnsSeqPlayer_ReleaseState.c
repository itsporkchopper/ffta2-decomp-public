#include "types.h"
typedef struct Ch { u32 *f0; u8 *f4; u8 *f8; u8 pad[0x20]; u8 f2c; } Ch;
extern u8 gNnsSequenceFreeList[];
extern u8 gNnsSequencePriorityList[];
extern void NNS_FndRemoveListObject(void *l, void *c);
extern void NNS_FndAppendListObject(void *l, void *c);
void NnsSeqPlayer_ReleaseState(Ch *c)
{
    u8 *p;
    if (c->f0 != 0) {
        *c->f0 = 0;
        c->f0 = 0;
    }
    p = c->f4;
    NNS_FndRemoveListObject(p, c);
    c->f4 = 0;
    if (c->f8 != 0) {
        NNS_FndAppendListObject(p + 0xc, c->f8);
        *(u32 *)(c->f8 + 0xc) = 0;
        c->f8 = 0;
    }
    NNS_FndRemoveListObject(gNnsSequencePriorityList, c);
    NNS_FndAppendListObject(gNnsSequenceFreeList, c);
    c->f2c = 0;
}
