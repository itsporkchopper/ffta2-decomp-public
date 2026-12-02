#include "battle_unit_sort_comparators.h"
s32 UnitSort_CompareRandomKeys(void *firstRecord, void *secondRecord)
{
    u32 *firstRecordWords = (u32 *)firstRecord;
    u32 *secondRecordWords = (u32 *)secondRecord;
    u32 secondRandomKey = secondRecordWords[1];
    u32 firstRandomKey = firstRecordWords[1];
    if (firstRandomKey < secondRandomKey) return -1;
    if (firstRandomKey > secondRandomKey) return 1;
    return 0;
}
