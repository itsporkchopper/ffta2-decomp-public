#include "types.h"
typedef struct { u8 p[4]; u16 a; } S;
extern S *SystemData_GetUnitFlagRecord(s32 i);
extern BOOL BitArray_Test(u32 a, s32 i);
#pragma opt_propagation off
u32 Unit_GetFirstFlagAnimationId(u32 v, s32 *out)
{
    u32 zero;
    u32 one;
    s32 i;
    *out = -1;
    if (v != 0) {
        i = 0; zero = i; one = 1;
        goto cond;
body:
        if (BitArray_Test(v, i) != 0) {
            S *s = SystemData_GetUnitFlagRecord(i);
            u32 ok;
            if (s == 0) goto end;
            ok = (s->a < 0xff) ? one : zero;
            if (ok) {
                *out = i;
                return s->a;
            }
        }
        i++;
cond:
        if (i < 0x49) goto body;
    }
end:
    return 1;
}
#pragma opt_propagation reset
