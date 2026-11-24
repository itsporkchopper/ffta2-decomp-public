#include "types.h"
#pragma opt_strength_reduction off
u8 *UnitActor_FindFreeCommand(u8 *manager)
{
    u32 i = 0;
    goto cond;
body:
    if ((*(u16 *)(manager + i * 0x20 + 0x1182) & 1) == 0) {
        return manager + 0x1170 + i * 0x20;
    }
    i++;
cond:
    if (i < 0x90) goto body;
    return 0;
}
