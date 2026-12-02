#include "types.h"

extern s32 Unit_PassesOrderCandidateStateChecks(s32 unit);
extern s32 Unit_GetBaseReadinessIncrement(s32 unit);

s32 Battle_IsUnitOrderCandidate(s32 unit)
{
    if (Unit_PassesOrderCandidateStateChecks(unit) == 0) return 0;
    return Unit_GetBaseReadinessIncrement(unit) > 0;
}
