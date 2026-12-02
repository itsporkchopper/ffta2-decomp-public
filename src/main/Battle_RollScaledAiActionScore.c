#include "battle_action.h"
extern u32 Rand_NextU32(u32 a);

s16 Battle_RollScaledAiActionScore(UnitAiRuntime *aiContext, s32 baseScore)
{
    s32 scaledScore = baseScore * aiContext->scoreRollScale / 100;
    if (scaledScore == 0) return 1;
    return Rand_NextU32(0) % scaledScore + 1;
}
