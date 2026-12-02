#include "types.h"

extern u16 *Unit_GetProperty(void *unit, s32 propertyId);
extern s32 ItemData_UsesDelayedMovementTransitionEffect(s32 itemId);

s32 Unit_UsesDelayedMovementTransitionEffect(void *a)
{
    u16 *p = Unit_GetProperty(a, 0x25);
    s32 i;
    i = 0;
    goto cond;
body:
    if (p[i] != 0) {
        if (ItemData_UsesDelayedMovementTransitionEffect(p[i]) != 0) return 1;
    }
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
