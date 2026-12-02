#include "battle_unit_sort_comparators.h"

#include "battle_action.h"
extern s32 Unit_GetProperty(void *, s32);
extern u32 abs(s32);

s32 UnitSort_CompareAsEqualForMeanPrimaryResourceMode(void *firstRecord, void *secondRecord)
{
    void **firstRecordWords = (void **)firstRecord;
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    void *unit = *firstRecordWords;
    u32 x, y;
    x = abs((s32)battleCurrentUnitAiRuntime->meanPrimaryResource - Unit_GetProperty(unit, 0x1d));
#ifdef BUGFIX
    y = abs((s32)battleCurrentUnitAiRuntime->meanPrimaryResource - Unit_GetProperty(*(void **)secondRecord, 0x1d));
#else
    //! @bug Both distances come from the first record, so every pair compares equal and sort mode 3 never orders units by distance from the mean primary resource.
    y = abs((s32)battleCurrentUnitAiRuntime->meanPrimaryResource - Unit_GetProperty(unit, 0x1d));
#endif
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
