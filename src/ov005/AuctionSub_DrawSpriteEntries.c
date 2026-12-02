#include "task.h"
#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_DrawSubSprites(s32, void *, s32, s32, s32, s32, s32, s32);
extern void MenuGraphics_QueueSubOam(void);

#pragma opt_strength_reduction off
void AuctionSub_DrawSpriteEntries(TaskRecord *task)
{
    s32 i;
    SubOam_ClearRange(0, -1);
    if (gAuctionSub->spriteDrawingEnabled != 0) {
        i = 0;
        goto c;
    b:
        {
            AuctionSubState *auctionSub = gAuctionSub;
            AuctionSubSpriteEntry *spriteEntry = &auctionSub->spriteEntries[i];
            if (spriteEntry->active != 0) {
                MenuGraphics_DrawSubSprites(-1, &auctionSub->sprites.lists[spriteEntry->metadataIndex], spriteEntry->x, spriteEntry->y, spriteEntry->priority, 0, -1, 0);
            }
            i++;
        }
    c:
        if (i < 0x30) goto b;
    }
    MenuGraphics_QueueSubOam();
}
#pragma opt_strength_reduction reset
