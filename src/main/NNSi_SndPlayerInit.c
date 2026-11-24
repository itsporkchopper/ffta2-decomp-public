#include "types.h"

typedef struct {
    u8 pad0[0x2c];
    u8 f2c;
    u8 pad2d[0xf];
    u8 f3c;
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
extern E data_02124224[];
extern void NNS_FndInitList(void *p, u32 n);
extern void NNS_FndAppendListObject(void *list, void *node);

void NNSi_SndPlayerInit(void)
{
    s32 i;
    Ch *c;
    E *e;
    NNS_FndInitList(gNnsSequencePriorityList, 0x14);
    NNS_FndInitList(gNnsSequenceFreeList, 0x14);
    c = gNnsSequencePlayers;
    for (i = 0; i < 16; i++, c++) {
        c->f2c = 0;
        c->f3c = i;
        NNS_FndAppendListObject(gNnsSequenceFreeList, c);
    }
    e = data_02124224;
    for (i = 0; i < 32; i++, e++) {
        NNS_FndInitList(e, 0xc);
        NNS_FndInitList((u8 *)e + 0xc, 0);
        e->f20 = 0x7f;
        e->f18 = 1;
        e->f1c = 0;
    }
}
