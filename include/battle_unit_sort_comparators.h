#ifndef BATTLE_UNIT_SORT_COMPARATORS_H
#define BATTLE_UNIT_SORT_COMPARATORS_H

#include "types.h"

typedef s32 (*BattleUnitSortComparator)(void *, void *);

extern const BattleUnitSortComparator gUnitListBattleUnitSortComparators[5];

s32 UnitSort_CompareTileDistanceToReferenceUnit(void *firstRecord, void *secondRecord);
s32 UnitSort_CompareCurrentPrimaryResourceDescending(void *firstRecord, void *secondRecord);
s32 UnitSort_CompareCurrentPrimaryResourceAscending(void *firstRecord, void *secondRecord);
s32 UnitSort_CompareAsEqualForMeanPrimaryResourceMode(void *firstRecord, void *secondRecord);
s32 UnitSort_CompareRandomKeys(void *firstRecord, void *secondRecord);

#endif
