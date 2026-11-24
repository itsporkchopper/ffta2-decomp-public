#include "types.h"

extern s32 Unit_SetPrimaryAbilityLearning(s32 a, s32 b, s32 c);

s32 Unit_ClearPrimaryAbilityLearning(s32 unit, s32 b)
{
    return Unit_SetPrimaryAbilityLearning(unit, b, 0);
}
