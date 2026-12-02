#include "battle_unit_sort_comparators.h"

const BattleUnitSortComparator gUnitListBattleUnitSortComparators[5] = {
    UnitSort_CompareTileDistanceToReferenceUnit,
    UnitSort_CompareCurrentPrimaryResourceDescending,
    UnitSort_CompareCurrentPrimaryResourceAscending,
    UnitSort_CompareAsEqualForMeanPrimaryResourceMode,
    UnitSort_CompareRandomKeys,
};
