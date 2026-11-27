#include "types.h"
extern u32 Unit_TestFlag(u32, u32);
extern u8 *SystemData_GetUnitFlagRecord(u32);
u32 UnitActor_GetUnitFlagRenderMode(u32 a)
{
    u32 i = 0;
    u32 r;
    goto cond;
body:
    if (Unit_TestFlag(a, i) != 0) {
        r = SystemData_GetUnitFlagRecord(i)[6] & 0x7f;
        if (r != 0) return r;
    }
    i++;
cond:
    if ((s32)i < 0x49) goto body;
    return 0;
}
