#include "battle_arrow_curve.h"
#include "item_data.h"

extern s32 ItemData_IsTypeFifteenOrSixteen(s32 itemId);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);

s32 BattleVisual_TryBuildItemArcBetweenUnits(s32 a, s32 b, s32 c, BattleTileArcResult *arcResultOut)
{
    ItemDataRecord *itemData = ItemData_GetRecord(c);
    u8 x, y, z, w;

    if (ItemData_IsTypeFifteenOrSixteen(c) == 0) return 0;
    x = (s8)Unit_GetBattleSlotProperty(a, 0x2e);
    y = (s8)Unit_GetBattleSlotProperty(a, 0x2f);
    z = (s8)Unit_GetBattleSlotProperty(b, 0x2e);
    w = (s8)Unit_GetBattleSlotProperty(b, 0x2f);
    return BattleVisual_BuildTileToTileArc(a, b, x, y, z, w, itemData->unk_05, arcResultOut, 1);
}
