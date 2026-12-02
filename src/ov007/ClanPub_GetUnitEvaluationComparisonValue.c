#include "unit_data.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);

s32 ClanPub_GetUnitEvaluationComparisonValue(u32 unit)
{
    u32 rowAndColumnCode;
    UnitEvaluationComparisonRow *comparisonRow;
    s32 rawComparisonValue;
    if (unit == 0) {
        return 0;
    }
    rowAndColumnCode = Unit_GetProperty(unit, 9);
    comparisonRow = SystemData_GetUnitEvaluationComparisonRow(rowAndColumnCode >> 2);
    switch (rowAndColumnCode & 3) {
    case 0:
        rawComparisonValue = comparisonRow->values[0];
        break;
    case 1:
        rawComparisonValue = comparisonRow->values[1];
        break;
    case 2:
        rawComparisonValue = comparisonRow->values[2];
        break;
    default:
        rawComparisonValue = comparisonRow->values[3];
        break;
    }
    return rawComparisonValue % 10 + 1;
}
