#include "unit_data.h"
#pragma opt_propagation off
BOOL Unit_IsFlagDrivenAnimationId(u32 v)
{
    u32 zero;
    u32 one;
    s32 i;
    i = 0; zero = i; one = 1;
    goto cond;
body:
    {
        UnitFlagRecord *unitFlags = SystemData_GetUnitFlagRecord(i);
        u32 t;
        u32 ok;
        if (unitFlags == 0) goto end;
        t = unitFlags->animationId;
        ok = (t < 0xff) ? one : zero;
        if (ok) {
            if (t == v) return 1;
        }
        i++;
    }
cond:
    if (i < 0x49) goto body;
end:
    return 0;
}
#pragma opt_propagation reset
