#pragma opt_strength_reduction off
#include "types.h"
extern u8 gUnitActorFirstStatusIconFlag[];
extern u8 data_0211e1fa[];
u8 UnitActor_GetStatusIconPaletteSelector(u32 id)
{
    u32 i = 0;
    goto cond;
body:
    if (id == gUnitActorFirstStatusIconFlag[i * 3]) {
        return data_0211e1fa[i * 3];
    }
    i++;
cond:
    if (gUnitActorFirstStatusIconFlag[i * 3] != 0x49) {
        goto body;
    }
    return 0;
}
