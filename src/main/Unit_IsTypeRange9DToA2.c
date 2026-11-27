#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
BOOL Unit_IsTypeRange9DToA2(u32 a)
{
    if (Unit_GetProperty(a, 6) == 0x9d || Unit_GetProperty(a, 6) == 0x9e || Unit_GetProperty(a, 6) == 0x9f
        || Unit_GetProperty(a, 6) == 0xa0 || Unit_GetProperty(a, 6) == 0xa1 || Unit_GetProperty(a, 6) == 0xa2) return 1;
    return 0;
}
