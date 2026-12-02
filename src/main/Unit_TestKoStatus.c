#include "types.h"
extern s32 Unit_TestFlagSafe(s32 unit, s32 flagIndex);
s32 Unit_TestKoStatus(s32 unit)
{
    return Unit_TestFlagSafe(unit, 1);
}
