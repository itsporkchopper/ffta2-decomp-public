#include "types.h"
typedef struct { u8 p[0x12]; u8 f12; } Q;
extern s32 BattleMapObject_PassesUnitInteractionFilter(void *);
extern s32 Unit_GetFootprintTiles(u8 *, void *, void *, void *);
extern Q *BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern Q *BattleMapObject_FindNextEntryAtTile(void *, u32, u32);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 BattleMapObject_HasEligibleFootprintInteraction(void *o, void *a, void *b, void *c)
{
    u8 buf[20];
    u8 *p1;
    u8 *p;
    s32 n;
    s32 i;
    Q *q;
    if (BattleMapObject_PassesUnitInteractionFilter(c) == 0) return 0;
    n = Unit_GetFootprintTiles(buf, c, a, b);
    i = 0;
    p = buf;
    p1 = buf + 1;
    goto cond;
body:
    q = BattleMapObject_FindFirstEntryAtTile(o, p[i * 2], p1[i * 2]);
    goto test;
inner:
    if (q->f12 == 0) return 1;
    q = BattleMapObject_FindNextEntryAtTile(q, p[i * 2], p1[i * 2]);
test:
    if (q != 0) goto inner;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
