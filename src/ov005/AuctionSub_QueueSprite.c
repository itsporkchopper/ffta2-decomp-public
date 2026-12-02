#include "auction_sub_state.h"

extern AuctionSubSpriteEntry *AuctionSub_FindInactiveSpriteEntry(void);

AuctionSubSpriteEntry *AuctionSub_QueueSprite(s32 metadataIndex, s32 x, s32 y, s32 priority, s32 spriteGroupId)
{
    AuctionSubSpriteEntry *p = AuctionSub_FindInactiveSpriteEntry();
    p->active = 1;
    p->x = x;
    p->y = y;
    p->metadataIndex = metadataIndex;
    p->priority = priority;
    p->groupId = spriteGroupId;
    return p;
}
