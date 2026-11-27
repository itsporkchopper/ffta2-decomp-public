#include "types.h"

typedef struct Node {
    u32 f0;
    struct Node *next;
    u32 f8;
    u16 fc;
} Node;

extern struct { u32 p0; u32 p4; Node *p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gEfxAuxTilePlaybackHeadAndResource[];
extern void DList_Remove(Node *, u8 *);
extern void Mem_FreeAny(Node *);
extern void EfxAux_ReleaseTilePlaybackListAndBuffers(void);

void EfxAux_RemoveSharedPlaybackNodeByKey(u32 key)
{
    Node *n;
    Node *nx;

    n = gEfxAuxSharedPlaybackHeadAndResource.p8;
    goto c;
b:
    nx = n->next;
    if (n->fc == key) {
        DList_Remove(n, gEfxAuxTilePlaybackHeadAndResource);
        Mem_FreeAny(n);
        goto e;
    }
    n = nx;
c:
    if (n != 0) goto b;
e:
    if (gEfxAuxSharedPlaybackHeadAndResource.p8 != 0) return;
    EfxAux_ReleaseTilePlaybackListAndBuffers();
}
