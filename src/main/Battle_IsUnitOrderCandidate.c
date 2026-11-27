#include "types.h"

extern s32 Unit_PassesOrderCandidateStateChecks(s32 a);
extern s32 Unit_GetBaseReadinessIncrement(s32 a);

s32 Battle_IsUnitOrderCandidate(s32 a)
{
    if (Unit_PassesOrderCandidateStateChecks(a) == 0) return 0;
    return Unit_GetBaseReadinessIncrement(a) > 0;
}
