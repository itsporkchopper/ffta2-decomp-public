#include "types.h"
typedef struct { s8 x, y; } P;
typedef struct { P p[4]; } T;
extern T gBattleCardinalHeightRayDirections;
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Battle_CollectHeightLimitedRayTiles(void *out, s32 h, s32 b, s32 c, s32 x, s32 y, s32 e, s32 f);
#pragma opt_strength_reduction off
s32 Battle_CollectCardinalHeightLimitedRayTiles(u16 *out, s32 a, s32 b, s32 c, s32 e, s32 f) {
    u32 i;
    s32 n = 0;
    T t = gBattleCardinalHeightRayDirections;
    s32 h;
    u32 k;
    h = Unit_GetBattleSlotProperty(a, 0x45);
    i = 0;
    goto cond;
body:
    k = i * 2;
    n += Battle_CollectHeightLimitedRayTiles(out == 0 ? 0 : out + n, h, b, c, ((s8 *)&t)[k], ((s8 *)(&t.p[0].y))[k], e, f);
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
