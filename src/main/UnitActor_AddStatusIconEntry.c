#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
#include "types.h"
extern u8 gUnitActorFirstStatusIconEntryActive[];
extern u8 gUnitActorFirstStatusIconUnit[];
extern u32 Unit_GetProperty(u32 o, u32 m);
extern void *Battle_GetContext(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
static inline BOOL chk(u32 d)
{
    return (Unit_GetProperty(d, 8) & 0x20) != 0;
}
BOOL UnitActor_AddStatusIconEntry(u32 d)
{
    u8 i;
    if (chk(d)) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (gUnitActorFirstStatusIconEntryActive[i * 0x24] == 0) {
        u8 *b;
        u32 off;
        Battle_GetContext();
        off = i * 0x24;
        b = gUnitActorFirstStatusIconEntryActive;
        MI_CpuFill8(b + off, 0, 0x24);
        *(u32 *)(gUnitActorFirstStatusIconUnit + off) = d;
        b[off] = 1;
        return 1;
    }
    i++;
cond:
    if (i < 0xc) {
        goto body;
    }
    return 0;
}
