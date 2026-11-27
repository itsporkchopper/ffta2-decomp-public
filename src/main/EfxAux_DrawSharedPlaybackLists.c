#include "types.h"

typedef struct Node {
    u32 f0;
    struct Node *next;
    u32 f8;
} Node;

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj;

extern struct { Node *p0; void *p4; Node *p8; Obj *pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern const s8 gEfxAuxTilePlaybackIndexBySelectorPrefix[];
extern void EfxAux_DrawPlaybackNode(void *, Node *, s32, s32);

#pragma opt_lifetimes off
void EfxAux_DrawSharedPlaybackLists(void)
{
    Node *n;

    if (gEfxAuxSharedPlaybackHeadAndResource.pc == 0) return;
    if (gEfxAuxSharedPlaybackHeadAndResource.pc->f40_0 == 1) return;
    n = gEfxAuxSharedPlaybackHeadAndResource.p8;
    goto c1;
b1:
    EfxAux_DrawPlaybackNode(gEfxAuxSharedPlaybackHeadAndResource.pc, n, gEfxAuxTilePlaybackIndexBySelectorPrefix[n->f8], 1);
    n = n->next;
c1:
    if (n != 0) goto b1;
    n = gEfxAuxSharedPlaybackHeadAndResource.p0;
    goto c2;
b2:
    EfxAux_DrawPlaybackNode(gEfxAuxSharedPlaybackHeadAndResource.p4, n, 0, 0);
    n = n->next;
c2:
    if (n != 0) goto b2;
}
