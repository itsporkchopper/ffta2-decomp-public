#include "types.h"
extern s32 Unit_ResolveSelector(u32 selector);
s32 EventScript_QueryUnitIsContextUnit(u32 unitSelector)
{
    s32 isContextUnit = 0;
    s32 unit = Unit_ResolveSelector(unitSelector & 0xff);
    s32 contextUnit = Unit_ResolveSelector(0x7f);
    if (unit != 0) {
        if (unit == contextUnit) isContextUnit = 1;
    }
    return isContextUnit;
}
