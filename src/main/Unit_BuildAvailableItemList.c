#include "types.h"
#include "unit.h"

extern u32 Unit_GetProperty(void *unit, s32 k);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void *Battle_CalculateUnitGrowthAverage(s32 k);
extern void *Unit_GetStockRecordCodeForGrowthAverage(void *p);
extern u32 Unit_GetStockRecordItemAtIndex(void *stockRecordId, s32 k);
extern s32 Inventory_MatchesItemSelectionFilter(u32 x, void *sel);
extern u32 Inventory_BuildAvailableItemList(s32 n, void *out, void *sel);

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0;
}

u8 Unit_BuildAvailableItemList(void *unit, s32 itemCapacity, u16 *out, void *filter)
{
    s32 ok = 1;
    u32 itemId;
    void *stockRecordCode;
    s32 k;
    u8 cnt;

    if (!c1(unit)) {
        if (!c4(unit)) {
            ok = 0;
        }
    }
    if (ok != 0) {
        stockRecordCode = Unit_GetStockRecordCodeForGrowthAverage(Battle_CalculateUnitGrowthAverage(0));
        cnt = 0;
        if (itemCapacity <= 0) {
            return 0;
        }
        if (out != 0) {
            MI_CpuFill8(out, cnt, itemCapacity * 2);
        }
        k = 0;
        goto cond;
    body:
        itemId = Unit_GetStockRecordItemAtIndex(stockRecordCode, k);
        if (cnt == itemCapacity) goto done;
        if (Inventory_MatchesItemSelectionFilter(itemId, filter) != 0) {
            if (out != 0) {
                out[cnt] = itemId;
            }
            cnt = cnt + 1;
        }
        k++;
    cond:
        if (k < 4) goto body;
    done:
        return cnt;
    }
    return Inventory_BuildAvailableItemList(itemCapacity, out, filter);
}
