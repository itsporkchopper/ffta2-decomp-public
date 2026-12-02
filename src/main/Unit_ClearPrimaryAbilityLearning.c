#include "types.h"

extern s32 Unit_SetPrimaryAbilityLearning(s32 unit, s32 b, s32 learned);

s32 Unit_ClearPrimaryAbilityLearning(s32 unit, s32 b)
{
    return Unit_SetPrimaryAbilityLearning(unit, b, 0);
}
