#include "types.h"

extern u8 *gAuctionSub;
extern void Obj_DestroyById(void *);

#pragma opt_strength_reduction off
void AuctionSub_DestroyRecordedTextObjects(s32 a)
{
    int i;
    if (a != 0) {
        i = 0;
        goto c1;
    b1:
        Obj_DestroyById(gAuctionSub + 0x390 + i * 4);
        i++;
    c1:
        if (i < *(s32 *)(gAuctionSub + 0x3d0)) goto b1;
        *(s32 *)(gAuctionSub + 0x3d0) = 0;
    } else {
        i = 2;
        goto c2;
    b2:
        Obj_DestroyById(gAuctionSub + 0x390 + i * 4);
        i++;
    c2:
        if (i < *(s32 *)(gAuctionSub + 0x3d0)) goto b2;
        *(s32 *)(gAuctionSub + 0x3d0) = 2;
    }
}
#pragma opt_strength_reduction reset
