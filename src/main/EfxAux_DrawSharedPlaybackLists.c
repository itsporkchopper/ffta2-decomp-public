#include "types.h"

typedef struct EfxAuxPlaybackNodeView {
    u32 f0;
    struct EfxAuxPlaybackNodeView *next;
    u32 playbackSelector;
} EfxAuxPlaybackNodeView;

typedef struct {
    u8 pad[0x40];
    u8 playbackBuffersSuspended : 1;
} EfxAuxPlaybackBufferGateView;

extern struct { EfxAuxPlaybackNodeView *p0; void *p4; EfxAuxPlaybackNodeView *p8; EfxAuxPlaybackBufferGateView *pc; } gEfxAuxSharedPlaybackHeadAndResource;
typedef struct {
    s8 playbackIndices[5];
    u8 unreferencedStorage[3];
} EfxAuxPlaybackIndices;

extern EfxAuxPlaybackIndices gEfxAuxTilePlaybackIndexBySelectorPrefix;
extern void EfxAux_DrawPlaybackNode(void *, EfxAuxPlaybackNodeView *, s32, s32);

#pragma opt_lifetimes off
void EfxAux_DrawSharedPlaybackLists(void)
{
    EfxAuxPlaybackNodeView *node;

    if (gEfxAuxSharedPlaybackHeadAndResource.pc == 0) return;
    if (gEfxAuxSharedPlaybackHeadAndResource.pc->playbackBuffersSuspended == 1) return;
    node = gEfxAuxSharedPlaybackHeadAndResource.p8;
    goto c1;
b1:
    EfxAux_DrawPlaybackNode(gEfxAuxSharedPlaybackHeadAndResource.pc, node, gEfxAuxTilePlaybackIndexBySelectorPrefix.playbackIndices[node->playbackSelector], 1);
    node = node->next;
c1:
    if (node != 0) goto b1;
    node = gEfxAuxSharedPlaybackHeadAndResource.p0;
    goto c2;
b2:
    EfxAux_DrawPlaybackNode(gEfxAuxSharedPlaybackHeadAndResource.p4, node, 0, 0);
    node = node->next;
c2:
    if (node != 0) goto b2;
}

// linker-alias: gEfxAuxTilePlaybackIndexBySelectorPrefixUnreferencedStorage gEfxAuxTilePlaybackIndexBySelectorPrefix 5 .data
EfxAuxPlaybackIndices gEfxAuxTilePlaybackIndexBySelectorPrefix = {
    {0, 2, 0, 3, 4},
    {0, 0, 0},
};
