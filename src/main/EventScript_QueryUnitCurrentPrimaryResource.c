#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(s32, s32);

s32 EventScript_QueryUnitCurrentPrimaryResource(u32 unitSelector)
{
    return Unit_GetProperty(Unit_ResolveSelector(unitSelector & 0xff), 0x1d);
}
