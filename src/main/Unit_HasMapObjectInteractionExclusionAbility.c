#include "types.h"
extern u32 Unit_GetProperty(u32 unit, s32 k);
BOOL Unit_HasMapObjectInteractionExclusionAbility(u32 o)
{
    return Unit_GetProperty(o, 0x29) == 0x369;
}
