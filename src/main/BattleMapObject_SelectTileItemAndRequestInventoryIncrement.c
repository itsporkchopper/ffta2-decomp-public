#include "types.h"
extern void *func_020fae00(void *, u32, u32);
extern u32 BattleMapObject_SelectItemAndRequestInventoryIncrement(void *, void *, void *);
u32 BattleMapObject_SelectTileItemAndRequestInventoryIncrement(void *a, u32 b, u32 c, void *d)
{
    void *r = func_020fae00(a, b, c);
    if (a == 0) return 0;
    return BattleMapObject_SelectItemAndRequestInventoryIncrement(a, r, d);
}
