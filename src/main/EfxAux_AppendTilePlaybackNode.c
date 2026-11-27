#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 f8;
    s16 fc;
    u8 pade[2];
    s32 f10;
    s32 f14;
    s32 f18;
} Node;

extern struct { u32 p0; u32 p4; Node *p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern u8 gEfxAuxTilePlaybackHeadAndResource[];
extern void EfxAux_AllocPlaybackBuffers(u32);
extern Node *Mem_AllocByCategory(u32, u32);
extern s32 Map_IsLoaded(void);
extern void Map_ProjectTileSurfacePosition(s16 *, s16 *, s16 *, u32, u32);
extern double _dflt(s32);
extern s32 _dfix(double);
extern void DList_Append(Node *, u8 *);

s32 EfxAux_AppendTilePlaybackNode(u32 a, u32 b, u32 c)
{
    Node *n;
    s16 x, y, z;

    if (gEfxAuxSharedPlaybackHeadAndResource.p8 == 0) EfxAux_AllocPlaybackBuffers(gEfxAuxSharedPlaybackHeadAndResource.pc);
    n = Mem_AllocByCategory(0x1c, 2);
    n->f8 = a;
    n->fc = (c | (b << 8)) + 1;
    if (Map_IsLoaded() != 0) {
        Map_ProjectTileSurfacePosition(&x, &y, &z, b, c);
        n->f10 = (x << 12) / 100;
        n->f14 = (-y << 12) / 100;
        n->f18 = _dfix(128.0 * (0.2 * _dflt(z)));
    }
    DList_Append(n, gEfxAuxTilePlaybackHeadAndResource);
    return n->fc;
}
