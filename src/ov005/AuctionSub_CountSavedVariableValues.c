#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

extern u8 *gAuctionSub;
extern s32 SaveData_GetByteVariable(u16);

#pragma opt_strength_reduction off
void AuctionSub_CountSavedVariableValues(void)
{
    s32 i, j, x;
    i = 0;
    goto c1;
b1:
    (gAuctionSub + i)[0x10] = 0;
    i++;
c1:
    if (i <= 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    j = 0xaa;
    goto c3;
b3:
    x = SaveData_GetByteVariable(j);
    if (x == i) {
        u32 b = (u32)gAuctionSub + 0x10; *(u8 *)(b + i) += 1;
    }
    j++;
c3:
    if (j <= 0xbd) goto b3;
    i++;
c2:
    if (i <= 0x1f) goto b2;
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
#pragma opt_propagation reset
