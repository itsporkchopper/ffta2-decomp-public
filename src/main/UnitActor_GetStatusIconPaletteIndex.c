#pragma opt_strength_reduction off
#include "types.h"
extern u8 data_0211e1f8[];
extern u8 data_0211e1f9[];
extern u8 data_0211e1fa[];
u8 UnitActor_GetStatusIconPaletteIndex(u32 id)
{
    u32 i = 0;
    goto cond;
body:
    if (id == data_0211e1f9[i * 3]) {
        return data_0211e1fa[i * 3];
    }
    i++;
cond:
    if (data_0211e1f8[i * 3] != 0x49) {
        goto body;
    }
    return 0;
}
