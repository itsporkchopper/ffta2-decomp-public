#include "types.h"
extern s32 Unit_TestFlag(u32 unit, s32 k);
BOOL Unit_IsReraiseStatusSet(u32 unit)
{
    return Unit_TestFlag(unit, 5) != 0;
}
