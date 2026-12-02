#include "types.h"
#pragma opt_lifetimes off

extern u32 Unit_IsTypeRange9DToA2(void *o);
extern u16 *Unit_GetProperty(void *unit, u32 k);
extern u32 ItemData_IsWeapon(u32 itemId);

u32 Unit_GetNthWeapon(void *o, s32 n)
{
    u32 res;
    u16 *p;
    s32 i;
    s32 cnt;
    if (Unit_IsTypeRange9DToA2(o) != 0) return 0;
    p = Unit_GetProperty(o, 0x25);
    res = 0;
    cnt = 0;
    i = 0;
    goto cond;
body:
    if (p[i] != 0 && ItemData_IsWeapon(p[i]) != 0) {
        if (cnt == n) {
            res = p[i];
            goto end;
        }
        cnt++;
    }
    i++;
cond:
    if (i < 5) goto body;
end:
    return res;
}
