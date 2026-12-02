#include "unit_data.h"
extern u32 Unit_TestFlag(u32, u32);
u32 UnitActor_GetUnitFlagRenderMode(u32 unit)
{
    u32 i = 0;
    u32 renderMode;
    goto cond;
body:
    if (Unit_TestFlag(unit, i) != 0) {
        renderMode = SystemData_GetUnitFlagRecord(i)->renderMode & 0x7f;
        if (renderMode != 0) return renderMode;
    }
    i++;
cond:
    if ((s32)i < 0x49) goto body;
    return 0;
}
