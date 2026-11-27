#include "types.h"

extern u8 *ItemData_GetRecord(s32 a);
extern s32 ItemData_IsTypeFifteenOrSixteen(s32 a);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 BattleVisual_BuildTileToTileArc(s32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, s32 h, s32 i);

s32 BattleVisual_TryBuildItemArcBetweenUnits(s32 a, s32 b, s32 c, s32 d)
{
    u8 *p = ItemData_GetRecord(c);
    u8 x, y, z, w;

    if (ItemData_IsTypeFifteenOrSixteen(c) == 0) return 0;
    x = (s8)Unit_GetBattleSlotProperty(a, 0x2e);
    y = (s8)Unit_GetBattleSlotProperty(a, 0x2f);
    z = (s8)Unit_GetBattleSlotProperty(b, 0x2e);
    w = (s8)Unit_GetBattleSlotProperty(b, 0x2f);
    return BattleVisual_BuildTileToTileArc(a, b, x, y, z, w, p[5], d, 1);
}
