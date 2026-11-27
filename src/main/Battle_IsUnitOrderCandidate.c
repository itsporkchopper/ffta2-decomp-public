#include "types.h"

extern s32 func_02061d18(s32 a);
extern s32 func_02060b98(s32 a);

s32 Battle_IsUnitOrderCandidate(s32 a)
{
    if (func_02061d18(a) == 0) return 0;
    return func_02060b98(a) > 0;
}
