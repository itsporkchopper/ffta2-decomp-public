#include "types.h"
typedef struct { u32 pad : 12; u32 m : 4; u32 pad2 : 1; u32 b17 : 1; } Q;
typedef struct { u8 pad[0xc0]; u32 fc0; } S;
typedef struct { u32 f0; u8 f4; u8 f5; } G;
extern G *gBattleCurrentUnitAiRuntime;
extern u32 UnitActor_GetUnit(S *s);
extern s32 Unit_TestFlag(u32 o, u32 n);
extern u32 Battle_GetContext(void);
extern u32 BattleMapObject_FindFirstEntryAtTile(u32 a, u32 b, u32 c);
extern u32 BattleMapObject_FindNextEntryAtTile(u32 a, u32 b, u32 c);
extern Q *BattleMapObject_GetTileData(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Battle_IsTileSearchDestinationAllowed(u32 a, u32 b, u32 c, u32 d);
static inline BOOL flag(u32 o, u32 n) { return (Unit_GetProperty(o, n) & 1) != 0; }
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Battle_IsActorTileAllowedBySearchAndObjects(S *s, u32 b, u32 c, u32 d)
{
    u32 y;
    u32 x;
    u32 p;
    Q *q;
    u32 o;
    u32 f;
    o = UnitActor_GetUnit(s);
    if (Unit_TestFlag(o, 0x1d) == 0) {
        p = BattleMapObject_FindFirstEntryAtTile(Battle_GetContext() + 0x328 + 0xc400, (u8)b, (u8)c);
        x = (u8)b;
        y = (u8)c;
        goto cond;
    body:
        q = BattleMapObject_GetTileData(p);
        if (flag(o, 8)) {
            if (q->m == 2) return 0;
        } else {
            switch (q->m) {
            case 1: return 0;
            case 2: break;
            default: break;
            }
            if (q->b17) return 0;
        }
        p = BattleMapObject_FindNextEntryAtTile(p, x, y);
    cond:
        if (p != 0) goto body;
    }
    f = s->fc0;
    if (f == 0) {
        if (b == Unit_GetBattleSlotProperty(o, 0x2e) || c == Unit_GetBattleSlotProperty(o, 0x2f)) return 1;
        return 0;
    }
    {
        G *g = gBattleCurrentUnitAiRuntime;
        if (g->f0 == o && d == 0) {
            return (g->f4 == b && g->f5 == c) ? 1 : 0;
        }
        return Battle_IsTileSearchDestinationAllowed(f, b, c, d);
    }
}
