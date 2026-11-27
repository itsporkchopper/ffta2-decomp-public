#include "types.h"
extern s32 Unit_IsEligibleForCommandLoopSelection(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
s32 Battle_CompareCommandLoopUnitPriority(u32 *pa, u32 *pb)
{
    u32 a = *pa;
    u32 b = *pb;
    if (Unit_IsEligibleForCommandLoopSelection(a) == 0 && Unit_IsEligibleForCommandLoopSelection(b) == 0)
        return 0;
    if (Unit_IsEligibleForCommandLoopSelection(a) != 0 && Unit_IsEligibleForCommandLoopSelection(b) == 0)
        return -1;
    if (Unit_IsEligibleForCommandLoopSelection(a) == 0 && Unit_IsEligibleForCommandLoopSelection(b) != 0)
        return 1;
    if (Unit_GetProperty(a, 0xe) > Unit_GetProperty(b, 0xe))
        return -1;
    return Unit_GetProperty(a, 0xe) < Unit_GetProperty(b, 0xe) ? 1 : 0;
}
