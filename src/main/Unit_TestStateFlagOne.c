#include "types.h"
extern s32 Unit_TestFlagSafe(s32 a, s32 b);
s32 Unit_TestStateFlagOne(s32 a)
{
    return Unit_TestFlagSafe(a, 1);
}
