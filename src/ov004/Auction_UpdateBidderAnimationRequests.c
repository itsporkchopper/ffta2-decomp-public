#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct {
    u16 a;
    u16 requestedAnimationId;
    s8 currentValue;
    s8 previousValue;
    u16 pad;
    s32 e;
} E;

extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void Auction_UpdateBidderAnimationRequests(void)
{
    int i = 0;
    goto cond;
body:
    {
        E *spriteState = (E *)(gAuction.p + 0xa10) + i;
        spriteState->requestedAnimationId = 0;
        if (spriteState->currentValue == 0) {
            spriteState->requestedAnimationId = 0x19;
        } else if (spriteState->currentValue < spriteState->previousValue) {
            spriteState->requestedAnimationId = 0x19;
        }
        i++;
        if (spriteState->currentValue > spriteState->previousValue) spriteState->requestedAnimationId = 4;
        spriteState->previousValue = spriteState->currentValue;
    }
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
