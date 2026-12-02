#include "types.h"
extern BOOL Unit_IgnoresHiddenStateFilter(u32 o);
extern s32 Unit_TestFlag(u32 unit, s32 k);
BOOL Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 unit)
{
    if (Unit_IgnoresHiddenStateFilter(observerUnit)) return 1;
    return Unit_TestFlag(unit, 0xe) == 0;
}
