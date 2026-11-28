#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern s32 Unit_CalculateDerivedProperty(u32 a, u32 b, u32 c);

extern float _ffltu(u32 v);

float ClanPub_CalculateBaseSlotEvaluationValue(u32 a)
{
    float r;
    if (a == 0) {
        return 0;
    }
    r = _ffltu(Unit_GetProperty(a, 0x1e)) / 10.0f;
    r = r + _ffltu(Unit_GetProperty(a, 0x20)) / 10.0f;
    r = r + (float)Unit_CalculateDerivedProperty(a, 0, 0x21) / 10.0f;
    r = r + (float)Unit_CalculateDerivedProperty(a, 0, 0x22) / 10.0f;
    r = r + (float)Unit_CalculateDerivedProperty(a, 0, 0x23) / 10.0f;
    r = r + (float)Unit_CalculateDerivedProperty(a, 0, 0x24) / 10.0f;
    return r / 6.0f;
}
