#include "types.h"
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestFlagSafe(s32 unit, s32 flagIndex);
extern s32 Unit_TestKoStatus(s32 unit);
extern s32 Unit_TestFlag(s32 unit, s32 k);
static inline BOOL z(s32 a)
{
    return Unit_GetProperty(a, 6) == 0;
}
s32 Unit_IsEligibleForCommandLoopSelection(s32 a)
{
    if (z(a)) return 0;
    if (Unit_TestKoStatus(a) != 0) return 0;
    if (Unit_TestFlagSafe(a, 2) != 0) return 0;
    if (Unit_TestFlag(a, 9) != 0) return 0;
    if (Unit_TestFlag(a, 0x18) != 0) return 0;
    if (Unit_TestFlag(a, 0) != 0) return 0;
    switch (Unit_TestFlag(a, 0x1b)) {
    default: return 0;
    case 0: return 1;
    }
}
