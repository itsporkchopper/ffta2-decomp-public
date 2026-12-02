#ifndef PARTY_MENU_UNIT_SORT_H
#define PARTY_MENU_UNIT_SORT_H

#include "types.h"

typedef s32 (*PartyMenuUnitComparator)(void *, void *);
PartyMenuUnitComparator UnitSort_GetComparator(s32 comparatorIndex);

s32 UnitSort_CompareAssignedNumbers(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareGrowthStageDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareMaximumPrimaryResourceDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareMaximumSecondaryResourceDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareAttackDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareDefenseDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareMagickDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareResistanceDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareBaseMovementCostLimitDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareBaseStepHeightLimitDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareEvasionDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareBaseReadinessIncrementDescending(void *firstEntry, void *secondEntry);
s32 UnitSort_CompareMvpValuesDescending(void *firstEntry, void *secondEntry);

#endif
