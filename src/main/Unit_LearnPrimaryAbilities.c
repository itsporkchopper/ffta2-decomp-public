#include "types.h"

extern s32 Unit_SetPrimaryAbilityLearning(s32 unit, s32 b, s32 learned);

s32 Unit_LearnPrimaryAbilities(s32 unit, s32 k)
{
    return Unit_SetPrimaryAbilityLearning(unit, k, 1);
}
