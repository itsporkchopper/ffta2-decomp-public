#include "types.h"

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x35];
    u8 f3d;
} Ch;

extern Ch *NNS_FndGetNextListObject(void *list, Ch *prev);
extern void NNS_FndInsertListObject(void *list, Ch *at, Ch *n);

void NnsSeqPlayer_InsertPlayerList(void *list, Ch *c)
{
    Ch *p = NNS_FndGetNextListObject(list, 0);
    while (p != 0) {
        if (c->f3d < p->f3d) {
            break;
        }
        p = NNS_FndGetNextListObject(list, p);
    }
    NNS_FndInsertListObject(list, p, c);
    c->f4 = list;
}
