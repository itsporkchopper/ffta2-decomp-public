#include "types.h"

extern u8 *gWorldMap;
extern s32 SaveData_GetByteVariable(u32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

void WorldMap_CountAssignmentsByBidder(void)
{
    s32 t, j, i, k;
    i = 0;
    goto c1;
b1:
    *(gWorldMap + i + 0x888a) = 0;
    i++;
c1:
    if (i <= 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    j = 0xaa;
    goto c3;
b3:
    t = SaveData_GetByteVariable((u16)j);
    if (t == i) {
        u8 *c = gWorldMap + 0x888a;
        (*(u8 (*)[1])(c + i))[0]++;
    }
    j++;
c3:
    if (j <= 0xbd) goto b3;
    i++;
c2:
    if (i <= 0x1f) goto b2;
}
