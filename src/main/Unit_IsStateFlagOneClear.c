#include "types.h"

extern s32 func_020621f8(s32 a);

s32 Unit_IsStateFlagOneClear(s32 a)
{
    switch (func_020621f8(a)) {
    default: return 0;
    case 0: return 1;
    }
}
