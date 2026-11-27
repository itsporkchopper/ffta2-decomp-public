#include "types.h"
extern void *BattleMapObject_GetTileData(void *);
extern u32 BattleMapObject_SelectItemByCalculation(void *, void *);
extern u32 Unit_GetProperty(void *, u32);
extern void Inventory_AdjustQuantity(u32, u32);
static inline s32 chk(void *id) { return (Unit_GetProperty(id, 8) & 1) != 0; }
u32 BattleMapObject_SelectItemAndRequestInventoryIncrement(void *a, void *b, void *c)
{
    u32 n = BattleMapObject_SelectItemByCalculation(c, BattleMapObject_GetTileData(b));
    if (chk(c)) return n;
    Inventory_AdjustQuantity(n, 1);
    return n;
}
