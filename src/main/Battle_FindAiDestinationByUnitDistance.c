#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern s32 Unit_IsTileTraversable(u32 a, s32 b, s32 c);
extern u8 *Battle_GetAiGridCellRecord(u8 *s, s32 a, s32 b);
extern s32 abs(s32 v);
extern void Array_SortGridIndicesByMode(u8 *s, s32 k, u32 n);
extern void Array_GetSortedGridCoordinates(u8 *s, s32 i, u8 *r, u8 *q);
extern s32 Battle_ClassifyUnitAiTileReachability(u8 *s, s32 a, s32 b);
extern s32 Battle_FindUnitReachableDestinationTowardTile(u8 *s, s32 a, s32 b, u8 *c, u8 *d);
s32 Battle_FindAiDestinationByUnitDistance(u8 *self, u32 id, u8 *out)
{
    u8 *base;
    u16 *cnt;
    s32 dx;
    s32 yy;
    s32 x;
    s32 y;
    u8 *e;
    s32 ys;
    s32 dy;
    u8 pr[2];
    s32 r;
    u32 xb;
    if ((*(u32 *)(self + 0x11008) & 2) == 0 || out == 0) return 0;
    base = self + 0x80 + *(s32 *)(self + 0x74) * 0x802;
    *(u16 *)(base + 0x800) = 0;
    pr[1] = Unit_GetBattleSlotProperty(id, 0x2e);
    pr[0] = Unit_GetBattleSlotProperty(id, 0x2f);
    y = 0;
    goto cy;
by:
    yy = y & 0xff;
    x = 0;
    cnt = (u16 *)(base + 0x800);
    goto cx;
bx:
    xb = x & 0xff;
    if (Unit_IsTileTraversable(*(u32 *)self, (s8)xb, (s8)yy) != 0) {
        e = Battle_GetAiGridCellRecord(self, x & 0xff, yy);
        dx = abs(pr[1] - x);
        dy = abs(pr[0] - y);
        dx += dy;
        if (dx > 0xff) dx = 0xff;
        e[2] = dx;
        ((u16 *)base)[((u16 *)base)[0x400]++] = self[8] * yy + (x & 0xff);
    }
    x++;
cx:
    if (x < self[8]) goto bx;
    y++;
cy:
    if (y < self[9]) goto by;
    if (*(u16 *)(base + 0x800) == 0) return 0;
    Array_SortGridIndicesByMode(self, 7, 0);
    x = 0xff;
    y = x;
    yy = 0;
    goto cd;
bd:
    Array_GetSortedGridCoordinates(self, yy, &pr[1], &pr[0]);
    r = Battle_ClassifyUnitAiTileReachability(self, pr[1], pr[0]);
    switch (r) {
    case 2:
        if (y == 0xff) return 0;
        break;
    case 0:
        out[0] = pr[1];
        out[1] = pr[0];
        return 1;
    case 1:
        y = pr[1];
        x = pr[0];
        break;
    }
    yy++;
cd:
    e = base + 0x800;
    if (yy >= *(u16 *)e) goto ex;
    if (y == 0xff) goto bd;
ex:
    if (y == 0xff) return 0;
    return Battle_FindUnitReachableDestinationTowardTile(self, y, x, out, out + 1);
}
