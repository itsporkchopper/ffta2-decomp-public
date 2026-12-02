#include "types.h"
#include "unit.h"

extern u32 Unit_GetProperty(void *unit, s32 k);
extern void *Battle_CalculateUnitGrowthAverage(s32 k);
extern void *Unit_GetStockRecordCodeForGrowthAverage(void *p);
extern u32 Unit_GetStockRecordItemAtIndex(void *stockRecordId, s32 k);
extern u32 Rand_NextU32(s32 k);

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0;
}

u16 Unit_GetRandomStockItem(void *unit)
{
    s32 ok = 1;
    u16 stockItems[4];
    u16 *stockItemBuffer;
    void *stockRecordCode;
    s32 k;

    if (!c1(unit)) {
        if (!c4(unit)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        return 0;
    }
    stockRecordCode = Unit_GetStockRecordCodeForGrowthAverage(Battle_CalculateUnitGrowthAverage(0));
    k = 0;
    stockItemBuffer = stockItems;
    goto cond;
body:
    stockItemBuffer[k] = Unit_GetStockRecordItemAtIndex(stockRecordCode, k);
    k++;
cond:
    if (k < 4) goto body;
    return stockItems[Rand_NextU32(0) & 3];
}
