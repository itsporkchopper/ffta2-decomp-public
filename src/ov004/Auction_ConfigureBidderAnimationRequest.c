#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct {
    u16 a;
    u16 requestedAnimationId;
    s8 c;
    s8 d;
    u16 pad;
    s32 e;
} E;

void Auction_ConfigureBidderAnimationRequest(int bidderIndex)
{
    E *spriteState;
    int y;
    int x;
    int animationId;
    u8 *auctionState;

    auctionState = gAuction.p;
    spriteState = (E *)(auctionState + 0xa10) + bidderIndex;
    y = x = 0;
    switch (*(u32 *)(auctionState + bidderIndex * 4u + 0x68u)) {
    case 0: animationId = 3; break;
    case 1: animationId = 1; break;
    case 2: animationId = 9; break;
    case 3:
        if (*(s8 *)(auctionState + bidderIndex + 0x92u) != 100) {
            y = 5;
            x = (s32)(*(u32 *)(auctionState + *(s8 *)(auctionState + 0x96d) * 4 + 0xf0) - *(u32 *)(auctionState + 0x60));
        }
        animationId = 6;
        break;
    case 4:
    case 5: animationId = 0x12; break;
    default: animationId = 0; break;
    }
    if (*(s8 *)(auctionState + bidderIndex + 0x8cu) != 0) animationId = 0;
    spriteState->requestedAnimationId = animationId;
    *(u8 *)(gAuction.p + bidderIndex + 0x8cu) = 0;
    *(u8 *)(gAuction.p + bidderIndex + 0x80u) = y;
    *(s32 *)(gAuction.p + bidderIndex * 4u + 0x98u) = x;
    *(s32 *)(gAuction.p + bidderIndex * 4u + 0xb0u) = x;
}
