#include "types.h"

extern s32 Unit_TestKoStatus(s32 unit);

s32 Unit_IsKoStatusClear(s32 unit)
{
    switch (Unit_TestKoStatus(unit)) {
    default: return 0;
    case 0: return 1;
    }
}
