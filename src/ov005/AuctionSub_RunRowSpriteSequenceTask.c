#include "auction_sub_state.h"

extern void AuctionSub_PlayMenuSound(u32);
extern AuctionSubSpriteEntry *AuctionSub_QueueSprite(s32 metadataIndex, s32 x, s32 y, s32 priority, s32 spriteGroupId);
extern void AuctionSub_DeactivateSpriteEntry(u8 *);

typedef struct { u32 a; u32 rowIndex; } S6;
typedef struct { u8 pad[8]; S6 *rowState; void (*yieldCallback)(s32); } AuctionSubRowSpriteTaskView;

void AuctionSub_RunRowSpriteSequenceTask(AuctionSubRowSpriteTaskView *task)
{
    AuctionSubSpriteEntry *spriteEntry;
    S6 *rowState;
    AuctionSub_PlayMenuSound(0x8019);
    rowState = task->rowState;
    spriteEntry = AuctionSub_QueueSprite(8, 0x80, (rowState->rowIndex << 5) + 0x60, 0, 2);
    do {
        task->yieldCallback(2);
        spriteEntry->metadataIndex++;
    } while (spriteEntry->metadataIndex != 0x1f);
    task->yieldCallback(2);
    AuctionSub_DeactivateSpriteEntry((u8 *)spriteEntry);
    rowState->a = 1;
}
