#include "party_menu_unit_sort.h"

const PartyMenuUnitComparator gUnitSortComparators[15] = {
    0,
    UnitSort_CompareAssignedNumbers,
    UnitSort_CompareGrowthStageDescending,
    UnitSort_CompareMaximumPrimaryResourceDescending,
    UnitSort_CompareMaximumSecondaryResourceDescending,
    UnitSort_CompareAttackDescending,
    UnitSort_CompareDefenseDescending,
    UnitSort_CompareMagickDescending,
    UnitSort_CompareResistanceDescending,
    UnitSort_CompareBaseMovementCostLimitDescending,
    UnitSort_CompareBaseStepHeightLimitDescending,
    UnitSort_CompareEvasionDescending,
    UnitSort_CompareBaseReadinessIncrementDescending,
    UnitSort_CompareMvpValuesDescending,
    0,
};

PartyMenuUnitComparator UnitSort_GetComparator(s32 comparatorIndex) {
    return gUnitSortComparators[comparatorIndex];
}
