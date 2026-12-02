#include "types.h"
#include "unit.h"

typedef struct {
    s8 pad[2];
    s8 equippedCount;
    s8 ownedCount;
} InventoryCountView;

extern u32 Unit_GetProperty(void *unit, s32 k);
extern InventoryCountView *Inventory_FindEntry(s32 itemId);

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0;
}

u8 Unit_GetAvailableItemCount(void *unit, s32 itemId)
{
    s32 ok = 1;
    InventoryCountView *inventoryEntry;

    if (!c1(unit)) {
        if (!c4(unit)) {
            ok = 0;
        }
    }
    if (ok != 0) {
        return 0x63;
    }
    inventoryEntry = Inventory_FindEntry(itemId);
    return inventoryEntry->ownedCount - inventoryEntry->equippedCount;
}
