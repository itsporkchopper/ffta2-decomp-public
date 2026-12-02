#include "types.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_CalculateDerivedProperty(u32 unit, u32 equipmentOverride, u32 kind);

extern float _ffltu(u32 v);

float ClanPub_CalculateBaseSlotEvaluationValue(u32 unit)
{
    float scoreSum;
    if (unit == 0) {
        return 0;
    }
    scoreSum = _ffltu(Unit_GetProperty(unit, 0x1e)) / 10.0f;
    scoreSum = scoreSum + _ffltu(Unit_GetProperty(unit, 0x20)) / 10.0f;
    scoreSum = scoreSum + (float)Unit_CalculateDerivedProperty(unit, 0, 0x21) / 10.0f;
    scoreSum = scoreSum + (float)Unit_CalculateDerivedProperty(unit, 0, 0x22) / 10.0f;
    scoreSum = scoreSum + (float)Unit_CalculateDerivedProperty(unit, 0, 0x23) / 10.0f;
    scoreSum = scoreSum + (float)Unit_CalculateDerivedProperty(unit, 0, 0x24) / 10.0f;
    return scoreSum / 6.0f;
}
