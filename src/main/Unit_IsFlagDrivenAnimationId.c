#include "types.h"
typedef struct { u8 p[4]; u16 a; } S;
extern S *SystemData_GetUnitFlagRecord(s32 i);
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
        S *s = SystemData_GetUnitFlagRecord(i);
        u32 t;
        u32 ok;
        if (s == 0) goto end;
        t = s->a;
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
