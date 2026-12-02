#include "types.h"

extern float ClanPub_CalculateBaseSlotEvaluationValue(u32 unit);
extern float ClanPub_GetEvaluationGroupMultiplier(u32 unit, u32 entryId, s32 flag);
extern float _fmul(float a, float b);
extern u32 _ffixu(float a);

u32 ClanPub_CalculateMemberSlotEvaluationValue(u32 unit, u32 entryId)
{
    float baseEvaluation;
    if (unit == 0) {
        return 0;
    }
    if (entryId >= 0x200) {
        return 0;
    }
    baseEvaluation = ClanPub_CalculateBaseSlotEvaluationValue(unit);
    return _ffixu(_fmul(baseEvaluation, ClanPub_GetEvaluationGroupMultiplier(unit, entryId, 0)));
}
