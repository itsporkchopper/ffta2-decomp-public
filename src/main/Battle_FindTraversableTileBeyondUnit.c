#include "types.h"

extern s32 func_02062228(void *, void *);
extern void Map_GetTileDimensions(u8 *, u8 *);
extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern u32 Map_GetMaskedTileFlags(s32, s32);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Unit_IsTileTraversable(void *, s32, s32);

#pragma opt_loop_invariants off
s32 Battle_FindTraversableTileBeyondUnit(void *a, void *b, u8 *c, u8 *d)
{
    u8 buf[2];
    s8 sr;
    u8 r;
    u8 x;
    s32 k;
    s32 col;
    s32 cnt;
    s32 j;
    s32 base;
    s32 row;
    u8 y;
    if (func_02062228(a, b) == 0) {
        return 0;
    }
    Map_GetTileDimensions(&buf[1], &buf[0]);
    x = Unit_GetBattleSlotProperty(a, 0x2e);
    y = Unit_GetBattleSlotProperty(a, 0x2f);
    base = (u8)(y + 2);
    j = 0;
    goto cj;
bj:
    row = base + j;
    if (row > buf[0]) {
        goto done;
    }
    r = row;
    sr = r;
    cnt = 0;
    k = -1;
    goto ck;
bk:
    col = x - k;
    if (Map_GetMaskedTileFlags((u8)col, r) & 4) {
        cnt++;
    }
    if (Unit_FindAtTile((u8)col, r) == 0) {
        if (Unit_IsTileTraversable(b, (s8)(u8)col, sr) != 0) {
            *c = col;
            *d = row;
            return 1;
        }
    }
    k++;
ck:
    if (k <= 1) goto bk;
    if (cnt >= 3) goto done;
    j++;
cj:
    if (j < 0x20) goto bj;
done:
    return 0;
}
