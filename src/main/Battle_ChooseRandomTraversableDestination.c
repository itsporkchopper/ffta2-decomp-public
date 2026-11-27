#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern s32 UnitList_CollectUnits(s32 a, s32 b, void *c, s32 d);
extern u8 *Mem_AllocHeap6OrHeap5Tail(u32 n);
extern void Map_GetTileDimensions(u8 *a, u8 *b);
extern void *UnitList_FindAtTileExcept(void *arr, s32 n, s32 x, s32 y, void *o);
extern s32 Unit_IsTileTraversable(void *o, s32 x, s32 y);
extern void *Unit_FindAtTile(u32 x, u32 y);
extern void MATH_QSort(void *base, s32 n, s32 sz, void *cmp, s32 e);
extern s32 Battle_CompareDestinationOffsetsByDistanceBand(void *a, void *b);
extern s32 Rand_NextHalfDifferenceOfModuloPairs(s32 n);
extern s32 abs(s32 x);
extern u16 Rand_NextU16(void);
extern void Mem_Free(void *p);

void Battle_ChooseRandomTraversableDestination(void *o, s32 ax, s32 ay, u8 *outx, u8 *outy)
{
    u32 tmp[12];
    u8 cols;
#define P ((s8 (*)[2])buf)
    s32 n;
    u32 x;
    u32 y;
    s32 i;
    s32 k;
    s8 dy;
    s32 first;
    s8 yy;
    s32 sum;
    s32 t;
    s32 cnt;
    u8 rows;
    s32 last;
    u8 *buf;

    cnt = UnitList_CollectUnits(5, 0, tmp, 0xc);
    buf = Mem_AllocHeap6OrHeap5Tail(0x800);
    Map_GetTileDimensions(&cols, &rows);
    n = 0;
    y = 0;
    goto cy;
by:
    dy = y - ay;
    yy = y;
    x = 0;
    goto cx;
bx:
    if (x == ax && y == ay) goto nx;
    if (UnitList_FindAtTileExcept(tmp, cnt, x, y, o) != 0) goto nx;
    if (Unit_IsTileTraversable(o, (s8)x, yy) == 0) goto nx;
    {
        void *p = Unit_FindAtTile(x, y);
        if (p != 0 && p != o) goto nx;
    }
    P[n][0] = x - ax;
    P[n][1] = dy;
    n++;
nx:
    x = (u8)(x + 1);
cx:
    if (x < cols) goto bx;
    y = (u8)(y + 1);
cy:
    if (y < rows) goto by;
    if (n <= 0) {
        *outx = ax;
        *outy = ay;
    } else {
        MATH_QSort(buf, n, 2, Battle_CompareDestinationOffsetsByDistanceBand, 0);
        k = abs(Rand_NextHalfDifferenceOfModuloPairs(n - 1));
        if (k >= n) k = n - 1;
        sum = abs(P[k][0]) + abs(P[k][1]);
        first = -1;
        last = -1;
        i = 0;
        goto c3;
b3:
        t = abs(P[i][0]) + abs(P[i][1]);
        if (t == sum) {
            if (first < 0) first = i;
        } else if (first >= 0) {
            last = i;
            goto d3;
        }
        i++;
c3:
        if (i < n) goto b3;
d3:
        if (last < 0) last = n;
        k = first + Rand_NextU16() % (last - first);
        if (k >= n) k = n - 1;
        *outx = (u32)ax + P[k][0];
        *outy = (u32)ay + P[k][1];
    }
    Mem_Free(buf);
}
