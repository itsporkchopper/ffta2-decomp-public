#include "types.h"
extern s32 BattleResult_GetOutcomeFlags();
extern s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(s32);
s32 BattleResult_IsAiTargetOutcomeAllowed(void)
{
    return BattleResult_AreOutcomeFlagsAllowedForAiTarget(BattleResult_GetOutcomeFlags());
}
