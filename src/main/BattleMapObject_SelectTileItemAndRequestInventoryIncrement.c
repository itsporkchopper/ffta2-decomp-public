#include "types.h"
extern void *BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern u32 BattleMapObject_SelectItemAndRequestInventoryIncrement(void *, void *, void *);
u32 BattleMapObject_SelectTileItemAndRequestInventoryIncrement(void *a, u32 b, u32 c, void *d)
{
    void *r = BattleMapObject_FindFirstEntryAtTile(a, b, c);
    if (a == 0) return 0;
    return BattleMapObject_SelectItemAndRequestInventoryIncrement(a, r, d);
}
