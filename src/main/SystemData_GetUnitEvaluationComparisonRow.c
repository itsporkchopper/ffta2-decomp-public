#include "unit_data.h"

UnitEvaluationComparisonRow *SystemData_GetUnitEvaluationComparisonRow(s32 idx)
{
    UnitEvaluationComparisonRow *t = SystemData_GetTable(SYSTEM_DATA_UNIT_EVALUATION_COMPARISON);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 194) {
        idx = 194;
    }
    return &t[idx];
}
