#include "types.h"

typedef struct Node {
    u32 f0;
    struct Node *next;
    u32 f8;
    u16 fc;
} Node;

extern struct { u32 p0; u32 p4; Node *p8; u32 pc; } data_02127cfc;
extern u8 data_02127d04[];
extern void DList_Remove(Node *, u8 *);
extern void Mem_FreeAny(Node *);
extern void EfxAux_ReleaseTilePlaybackListAndBuffers(void);

void EfxAux_RemoveSharedPlaybackNodeByKey(u32 key)
{
    Node *n;
    Node *nx;

    n = data_02127cfc.p8;
    goto c;
b:
    nx = n->next;
    if (n->fc == key) {
        DList_Remove(n, data_02127d04);
        Mem_FreeAny(n);
        goto e;
    }
    n = nx;
c:
    if (n != 0) goto b;
e:
    if (data_02127cfc.p8 != 0) return;
    EfxAux_ReleaseTilePlaybackListAndBuffers();
}
