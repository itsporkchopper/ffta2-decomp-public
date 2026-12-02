#include "task.h"
#include "auction_state.h"

extern AuctionControl gAuction;

extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 c, s32 d, s32 priority, s32 colorMode, s32 paletteOverride, s32 objMode);
extern void MenuGraphics_QueueSubOam(void);

#pragma opt_strength_reduction off
void Auction_UpdateBlinkSprites(TaskRecord *task)
{
    s32 i;
    if (gAuction.auxGraphics == 0) return;
    SubOam_ClearRange(0, -1);
    i = 0;
    goto cond;
body:
    {
        AuctionBlinkSprite *blinkSprite = &gAuction.auxGraphics->blinkSprites[i];
        if (blinkSprite->active != 0) {
            s16 metadataIndex = blinkSprite->alternateFrame != 0 ? blinkSprite->secondMetadataIndex : blinkSprite->firstMetadataIndex;
            MenuGraphics_DrawSubSprites(-1, &gAuction.auxGraphics->sprites.lists[metadataIndex], 0x80, 0x60, blinkSprite->drawAttribute, 0, -1, 0);
            if (blinkSprite->toggleCounter < 0x18) blinkSprite->toggleCounter++;
            if (blinkSprite->toggleCounter >= 0x18) {
                blinkSprite->toggleCounter = 0;
                blinkSprite->alternateFrame ^= 1;
            }
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    MenuGraphics_QueueSubOam();
}
#pragma opt_strength_reduction reset
