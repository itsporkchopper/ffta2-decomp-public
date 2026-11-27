#pragma opt_strength_reduction off
#include "types.h"
extern u8 gUnitActorFirstStatusIconEntryActive[];
extern u8 gUnitActorFirstStatusIconUnit[];
extern u32 Unit_GetProperty(u32 o, u32 m);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
static inline BOOL chk(u32 d)
{
    return (Unit_GetProperty(d, 8) & 0x20) != 0;
}
BOOL UnitActor_RemoveStatusIconEntryByUnit(u32 d)
{
    u32 i;
    u32 *q;
    if (chk(d)) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (gUnitActorFirstStatusIconEntryActive[i * 0x24] == 1 && (q = (u32 *)(gUnitActorFirstStatusIconUnit + i * 0x24), *q == d)) {
        MI_CpuFill8(gUnitActorFirstStatusIconEntryActive + i * 0x24, 0, 0x24);
        return 1;
    }
    i++;
cond:
    if (i < 0xc) {
        goto body;
    }
    return 0;
}
