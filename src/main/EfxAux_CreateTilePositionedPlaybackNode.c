#include "types.h"

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
    s32 f14;
} Node;

typedef struct { s16 x, y, z; } V3;

extern Node *EfxAux_CreateKeyedPlaybackNode(u8);
extern s32 Map_IsLoaded(void);
extern void Map_GetTileSurfaceWorldPosition(s16 *, s16 *, s16 *, u32, u32);
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern s32 Map_GetWorldPositionDepthOffsetThunk(V3 *);
extern double _dflt(s32);
extern s32 _dfix(double);

s32 EfxAux_CreateTilePositionedPlaybackNode(u8 key, u32 a, u32 b, s32 c, s8 d, s8 e)
{
    Node *n;
    V3 t;
    s16 ox, oy, oz;
    s16 x, y, z;

    n = EfxAux_CreateKeyedPlaybackNode(key);
    if (n == 0) return 0;
    if (Map_IsLoaded() != 0) {
        Map_GetTileSurfaceWorldPosition(&x, &y, &z, a, b);
        x = x + c;
        y = y + d;
        t.x = x;
        t.y = y;
        z = z + e;
        t.z = z;
        Map_ProjectWorldPosition(&ox, &oy, &oz, x, y, z);
        n->fc = (ox << 12) / 100;
        n->f10 = (-oy << 12) / 100;
        oz = oz + Map_GetWorldPositionDepthOffsetThunk(&t);
        n->f14 = _dfix(128.0 * (0.2 * _dflt(oz)));
    }
    return 1;
}
