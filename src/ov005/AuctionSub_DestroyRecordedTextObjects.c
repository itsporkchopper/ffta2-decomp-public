#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void Obj_DestroyById(void *);

#pragma opt_strength_reduction off
void AuctionSub_DestroyRecordedTextObjects(s32 destroyAll)
{
    int i;
    if (destroyAll != 0) {
        i = 0;
        goto c1;
    b1:
        Obj_DestroyById(&gAuctionSub->recordedTextObjectIds[i]);
        i++;
    c1:
        if (i < gAuctionSub->recordedTextObjectCount) goto b1;
        gAuctionSub->recordedTextObjectCount = 0;
    } else {
        i = 2;
        goto c2;
    b2:
        Obj_DestroyById(&gAuctionSub->recordedTextObjectIds[i]);
        i++;
    c2:
        if (i < gAuctionSub->recordedTextObjectCount) goto b2;
        gAuctionSub->recordedTextObjectCount = 2;
    }
}
#pragma opt_strength_reduction reset
