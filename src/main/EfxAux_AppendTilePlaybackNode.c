#include "map_projection.h"

typedef struct {
    u8 pad0[8];
    u32 playbackSelector;
    s16 nodeKey;
    u8 pade[2];
    s32 translationX;
    s32 translationY;
    s32 translationZ;
} EfxAuxTilePlaybackNodeView;

extern struct { u32 p0; u32 p4; EfxAuxTilePlaybackNodeView *p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gEfxAuxTilePlaybackHeadAndResource[];
extern void EfxAux_AllocPlaybackBuffers(u32);
extern EfxAuxTilePlaybackNodeView *Mem_AllocByCategory(u32, u32);
extern s32 Map_IsLoaded(void);
extern double _dflt(s32);
extern s32 _dfix(double);
extern void DList_Append(EfxAuxTilePlaybackNodeView *, u8 *);

s32 EfxAux_AppendTilePlaybackNode(u32 playbackSelector, u32 tileX, u32 tileY)
{
    EfxAuxTilePlaybackNodeView *node;
    s16 x, y, z;

    if (gEfxAuxSharedPlaybackHeadAndResource.p8 == 0) EfxAux_AllocPlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.pc);
    node = Mem_AllocByCategory(0x1c, 2);
    node->playbackSelector = playbackSelector;
    node->nodeKey = (tileY | (tileX << 8)) + 1;
    if (Map_IsLoaded() != 0) {
        Map_ProjectTileSurfacePosition(&x, &y, &z, tileX, tileY);
        node->translationX = (x * 0x1000) / 100;
        node->translationY = (-y * 0x1000) / 100;
        node->translationZ = _dfix(128.0 * (0.2 * _dflt(z)));
    }
    DList_Append(node, gEfxAuxTilePlaybackHeadAndResource);
    return node->nodeKey;
}
