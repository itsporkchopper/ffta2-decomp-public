#include "types.h"

extern const char gBattleVisualFindActionUnitAtTileArgumentFormat[];
extern s32 ScriptVm_ReadArguments();
extern u8 *Battle_GetContext(void);
extern u32 Battle_GetPrimaryActionUnitList(u32 a);
extern u32 *Battle_GetNextActionUnitEntry(u32 a, u32 *b);
extern u32 UnitActor_FindByUnit(u8 *a, u32 b);
extern void UnitActor_GetEffectiveTilePosition(u32 a, u8 *b, u8 *c);

u32 BattleVisual_FindActionUnitAtTileNative(u32 self, u32 list)
{
    u8 c, d;
    s32 x, y;
    u32 *p;
    ScriptVm_ReadArguments(self, gBattleVisualFindActionUnitAtTileArgumentFormat, &x, &y);
    p = (u32 *)Battle_GetPrimaryActionUnitList(list);
    goto cond;
    body:
    {
        u32 r = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, p[4]);
        if (r != 0) {
            UnitActor_GetEffectiveTilePosition(r, &c, &d);
            if (c == x && d == y) return p[4];
        }
        p = Battle_GetNextActionUnitEntry(list, p);
    }
    cond:
    if (p != 0) goto body;
    return 0;
}
