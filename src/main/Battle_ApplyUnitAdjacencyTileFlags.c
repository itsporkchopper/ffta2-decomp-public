#include "types.h"
extern void Map_GetTileDimensions(u8 *, u8 *);
extern u32 Unit_GetProperty(u32, u32);
extern s32 Battle_CountUnitMatches(u32, u32, u32, u32);
extern s32 Battle_BuildAdjacentUnitRelationScores(u8 *, u32);
extern void SaveData_UpdateTileFlagRectangle(u32, u32, u32, u32, u32, u32, u32);
static inline BOOL fl(u32 a) { return (Unit_GetProperty(a, 8) & 1) != 0; }
void Battle_ApplyUnitAdjacencyTileFlags(u32 a)
{
    struct { u8 b0; u8 b1; u8 buf[0xc0]; } l;
    u8 *e;
    s32 n, i, v, cnt;
    Map_GetTileDimensions(&l.b1, &l.b0);
    cnt = Battle_CountUnitMatches((u8)(fl(a) ? 2 : 5), 1, 0, 1);
    if (cnt > 1) v = 9; else v = 10;
    n = Battle_BuildAdjacentUnitRelationScores(l.buf, a);
    SaveData_UpdateTileFlagRectangle(2, 1, v, 0, 0, l.b1, l.b0);
    e = l.buf;
    i = 0;
    goto cond;
body:
    SaveData_UpdateTileFlagRectangle(2, 0, 0, e[0], e[1], e[0], e[1]);
    SaveData_UpdateTileFlagRectangle(2, 1, e[2], e[0], e[1], e[0], e[1]);
    i++;
    e += 4;
cond:
    if (i < n) goto body;
}
