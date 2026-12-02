#include "auction_state.h"

extern AuctionBlinkSprite *Auction_FindFreeBlinkSprite(void);

AuctionBlinkSprite *Auction_StartBlinkSprite(s16 firstMetadataIndex, s16 secondMetadataIndex, u8 drawAttribute)
{
    AuctionBlinkSprite *blinkSprite = Auction_FindFreeBlinkSprite();
    blinkSprite->active = 1;
    blinkSprite->firstMetadataIndex = firstMetadataIndex;
    blinkSprite->secondMetadataIndex = secondMetadataIndex;
    blinkSprite->toggleCounter = 0;
    blinkSprite->alternateFrame = 0;
    blinkSprite->drawAttribute = drawAttribute;
    return blinkSprite;
}
