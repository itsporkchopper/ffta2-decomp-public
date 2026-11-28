#include "types.h"
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Unit_TestStateFlagOne(s32 a);
extern s32 Unit_TestFlag(s32 a, s32 b);
extern void Unit_GetBaseReadinessIncrement(s32 a);
static inline BOOL z(s32 a)
{
    return Unit_GetProperty(a, 6) == 0;
}
s32 Unit_IsEligibleForCurrentOrderSelection(s32 a)
{
    if (z(a)) return 0;
    if (Unit_TestStateFlagOne(a) != 0) return 0;
    if (Unit_TestFlag(a, 9) != 0) return 0;
    if (Unit_TestFlag(a, 0) != 0) return 0;
    Unit_GetBaseReadinessIncrement(a);
    return 1;
}
