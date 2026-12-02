#include "types.h"

typedef struct EfxAuxTilePlaybackNodeView {
    u32 f0;
    struct EfxAuxTilePlaybackNodeView *next;
    u32 playbackSelector;
    u16 nodeKey;
} EfxAuxTilePlaybackNodeView;

extern struct { u32 p0; u32 p4; EfxAuxTilePlaybackNodeView *p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gEfxAuxTilePlaybackHeadAndResource[];
extern void DList_Remove(EfxAuxTilePlaybackNodeView *, u8 *);
extern void Mem_FreeAny(EfxAuxTilePlaybackNodeView *);
extern void EfxAux_ReleaseTilePlaybackListAndBuffers(void);

void EfxAux_RemoveSharedPlaybackNodeByKey(u32 key)
{
    EfxAuxTilePlaybackNodeView *node;
    EfxAuxTilePlaybackNodeView *nextNode;

    node = gEfxAuxSharedPlaybackHeadAndResource.p8;
    goto c;
b:
    nextNode = node->next;
    if (node->nodeKey == key) {
        DList_Remove(node, gEfxAuxTilePlaybackHeadAndResource);
        Mem_FreeAny(node);
        goto e;
    }
    node = nextNode;
c:
    if (node != 0) goto b;
e:
    if (gEfxAuxSharedPlaybackHeadAndResource.p8 != 0) return;
    EfxAux_ReleaseTilePlaybackListAndBuffers();
}
