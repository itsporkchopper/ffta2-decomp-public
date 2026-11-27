#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 ClanPub_GetEvaluationGroupMultiplier(u32 a, u32 id, s32 flag);
extern u32 _fmul(u32 a, u32 b);
extern s32 _ffix(u32 a);
extern u32 _fflt(s32 a);

s32 ClanPub_CalculateAdjustedGrowthStage(u32 unit, u32 entryId, s32 flag)
{
    s32 growthStage = Unit_GetProperty(unit, 0xe);
    u32 multiplierBits = ClanPub_GetEvaluationGroupMultiplier(unit, entryId, flag);
    return _ffix(_fmul(_fflt(growthStage), multiplierBits));
}
