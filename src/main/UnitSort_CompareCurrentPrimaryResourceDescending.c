#include "battle_unit_sort_comparators.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);

s32 UnitSort_CompareCurrentPrimaryResourceDescending(void *firstRecord, void *secondRecord)
{
    u32 *firstRecordWords = (u32 *)firstRecord;
    u32 *secondRecordWords = (u32 *)secondRecord;
    u32 secondUnit = *secondRecordWords;
    u32 firstResource = Unit_GetProperty(*firstRecordWords, 0x1d);
    u32 secondResource = Unit_GetProperty(secondUnit, 0x1d);
    if (firstResource > secondResource) return -1;
    if (firstResource < secondResource) return 1;
    return 0;
}
