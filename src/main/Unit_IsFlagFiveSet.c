#include "types.h"
extern s32 Unit_TestFlag(u32 o, s32 k);
BOOL Unit_IsFlagFiveSet(u32 o)
{
    return Unit_TestFlag(o, 5) != 0;
}
