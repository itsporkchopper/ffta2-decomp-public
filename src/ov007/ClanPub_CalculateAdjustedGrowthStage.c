#include "types.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern float ClanPub_GetEvaluationGroupMultiplier(u32 unit, u32 entryId, s32 flag);
extern float _fmul(float a, float b);
extern s32 _ffix(float a);
extern float _fflt(s32 a);

s32 ClanPub_CalculateAdjustedGrowthStage(u32 unit, u32 entryId, s32 flag)
{
    s32 growthStage = Unit_GetProperty(unit, 0xe);
    float multiplier = ClanPub_GetEvaluationGroupMultiplier(unit, entryId, flag);
    return _ffix(_fmul(_fflt(growthStage), multiplier));
}
