#include "types.h"
extern s32 UnitList_CollectUnits(s32 a, s32 b, void *c, s32 d);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 k);
extern void *UnitList_FindAtTileExcept(void *arr, s32 n, s32 x, s32 y, void *o);
extern s32 Unit_IsTileTraversable(void *o, s32 x, s32 y);
extern void *Unit_FindAtTile(u32 x, u32 y);
extern s32 abs(s32 x);
extern const s8 gBattleNearbyDestinationTileOffsets[];

void Battle_FindNearbyTraversableUnitDestination(void *p, void *o, u32 px, u32 py, u8 *outx, u8 *outy)
{
    u32 tmp[12];
    s32 cnt;
    s8 cx, cy;
    s32 best;
    s32 j;
    u32 k;
    const s8 *t;
    s8 nx, ny;
    s32 d;

    *outx = px;
    *outy = py;
    cnt = UnitList_CollectUnits(5, 0, tmp, 0xc);
    cx = (u8)Unit_GetBattleSlotProperty(p, 0x2e);
    cy = (u8)Unit_GetBattleSlotProperty(p, 0x2f);
    best = 0xffff;
    t = gBattleNearbyDestinationTileOffsets;
    j = 0;
    goto cj;
bj:
    k = 0;
    goto ck;
bk:
    nx = (u8)(t[0] + cx);
    ny = (u8)(t[1] + cy);
    if (Unit_IsTileTraversable(o, nx, ny) == 0) goto nk;
    if (UnitList_FindAtTileExcept(tmp, cnt, (u8)nx, (u8)ny, o) != 0) goto nk;
    {
        void *q = Unit_FindAtTile(px, py);
        if (q != 0 && q != o) goto nk;
    }
    d = abs(nx - px);
    d += abs(ny - py);
    if (best > d) {
        best = d;
        *outx = nx;
        *outy = ny;
    }
nk:
    k++;
    t += 2;
ck:
    if (k < 6) goto bk;
    if (*outx != px || *outy != py) return;
    j++;
cj:
    if (j < 2) goto bj;
}
