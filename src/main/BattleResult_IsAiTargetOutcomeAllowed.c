#include "types.h"
extern s32 BattleResult_GetOutcomeFlags(void *a, s32 b);
extern s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(s32);
s32 BattleResult_IsAiTargetOutcomeAllowed(void *a, s32 b)
{
    return BattleResult_AreOutcomeFlagsAllowedForAiTarget(BattleResult_GetOutcomeFlags(a, b));
}
