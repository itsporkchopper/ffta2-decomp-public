#include "types.h"

extern s32 Unit_TestStateFlagOne(s32 a);

s32 Unit_IsStateFlagOneClear(s32 a)
{
    switch (Unit_TestStateFlagOne(a)) {
    default: return 0;
    case 0: return 1;
    }
}
