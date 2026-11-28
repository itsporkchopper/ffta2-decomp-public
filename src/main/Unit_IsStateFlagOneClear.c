#include "types.h"

extern s32 Unit_TestStateFlagOne(s32 unit);

s32 Unit_IsStateFlagOneClear(s32 unit)
{
    switch (Unit_TestStateFlagOne(unit)) {
    default: return 0;
    case 0: return 1;
    }
}
