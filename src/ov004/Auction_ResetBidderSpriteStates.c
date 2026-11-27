#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern int Auction_GetBidderListCount(void);

typedef struct {
    u16 currentAnimationId;
    u16 requestedAnimationId;
    u8 c;
    u8 d;
    u16 pad;
    s32 contextHandle;
} E;

#pragma opt_strength_reduction off
void Auction_ResetBidderSpriteStates(void)
{
    int i = 0;
    E *spriteStates = (E *)(gAuction.p + 0xa10);
    goto cond;
body:
    spriteStates[i].contextHandle = 0;
    spriteStates[i].currentAnimationId = 0;
    spriteStates[i].requestedAnimationId = 0;
    spriteStates[i].c = 0;
    spriteStates[i].d = 0;
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
