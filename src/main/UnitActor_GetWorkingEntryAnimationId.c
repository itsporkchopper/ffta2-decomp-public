#include "types.h"

s32 UnitActor_GetWorkingEntryAnimationId(s32 a, s32 b)
{
    switch (a) {
    case 0:
        if (b != 0) return 2;
        return 8;
    case 1:
        return 0;
    default:
        return 0x11;
    }
}
