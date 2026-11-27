#include "types.h"
extern BOOL Unit_IgnoresHiddenStateFilter(u32 o);
extern s32 Unit_TestFlag(u32 o, s32 k);
BOOL Unit_PassesObserverHiddenStateFilter(u32 a, u32 b)
{
    if (Unit_IgnoresHiddenStateFilter(a)) return 1;
    return Unit_TestFlag(b, 0xe) == 0;
}
