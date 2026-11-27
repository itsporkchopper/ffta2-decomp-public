#include "types.h"
typedef struct { u8 f0; u8 f1; u8 p2[2]; u32 f4; u8 f8; } S;
extern s32 Map_IsLoaded(void);
extern s32 Map_GetTileInfo(S *, s32, u8);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
s32 Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, u8 g)
{
    S s;
    if (Map_IsLoaded() == 0) return 0;
    if (Map_GetTileInfo(&s, d, g) == 0) {
        Map_TileToWorldPosition(a, b, c, d, 0, g);
        return 0;
    }
    Map_TileToWorldPosition(a, b, c, d, s.f1, g);
    if (b != 0 && (s.f4 & 0x40) != 0) {
        *b -= s.f8 << 3;
    }
    return 1;
}
