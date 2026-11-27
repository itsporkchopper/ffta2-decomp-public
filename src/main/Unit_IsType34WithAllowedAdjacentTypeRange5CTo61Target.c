#include "types.h"

extern s32 Unit_IsType34(void);
extern s32 Unit_IsAdjacentTypeRange5CTo61TargetAllowed(s32, s32);

s32 Unit_IsType34WithAllowedAdjacentTypeRange5CTo61Target(s32 a)
{
    s32 r = Unit_IsType34();
    if (r == 0) return r;
    if (Unit_IsAdjacentTypeRange5CTo61TargetAllowed(a, 1)) return 1;
    if (Unit_IsAdjacentTypeRange5CTo61TargetAllowed(a, 2)) return 1;
    if (Unit_IsAdjacentTypeRange5CTo61TargetAllowed(a, 3)) return 1;
    if (Unit_IsAdjacentTypeRange5CTo61TargetAllowed(a, 0)) return 1;
    return 0;
}
