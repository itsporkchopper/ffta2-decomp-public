#include "save_data.h"
#include "unit.h"
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
extern u32 BattleMapObject_SelectItemByCalculation(void *, SaveMapObjectTileData *);
extern u32 Unit_GetProperty(void *, u32);
extern void Inventory_AdjustQuantity(u32, u32);
static inline s32 chk(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
u32 BattleMapObject_SelectItemAndRequestInventoryIncrement(void *a, void *mapObjectEntry, void *unit)
{
    u32 itemId = BattleMapObject_SelectItemByCalculation(unit, BattleMapObject_GetTileData(mapObjectEntry));
    if (chk(unit)) return itemId;
    Inventory_AdjustQuantity(itemId, 1);
    return itemId;
}
