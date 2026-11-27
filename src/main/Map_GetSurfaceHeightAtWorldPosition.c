#include "types.h"
typedef struct { u8 f0; u8 f1; u8 p2[2]; u32 f4; u8 f8; u8 f9; } S;
extern s32 Map_IsLoaded(void);
extern void Map_WorldToTilePosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern s32 Map_GetTileInfo(S *, u8, u8);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
s16 Map_GetSurfaceHeightAtWorldPosition(s32 a, s32 b)
{
    S s;
    s16 v10, ve, vc, va, v8;
    s32 t;
    if (Map_IsLoaded() == 0) return 0;
    Map_WorldToTilePosition(&v10, 0, &ve, a, 0, b);
    if (Map_GetTileInfo(&s, v10, ve) == 0) return 0;
    Map_TileToWorldPosition(&vc, &va, &v8, v10, s.f1, ve);
    if ((s.f4 & 0x40) == 0) return va;
    switch (s.f9) {
    case 0:
        v8 = b - (s16)(v8 - 0x10);
        t = v8;
        break;
    case 3:
        vc = a - (s16)(vc - 0x10);
        t = vc;
        break;
    default:
        return va;
    }
    if (s.f8 == 1) t = t / 2;
    return va - t;
}
