#include "auction_sub_state.h"

extern AuctionSubSpriteEntry *AuctionSub_QueueSprite(s32 metadataIndex, s32 x, s32 y, s32 priority, s32 spriteGroupId);

void AuctionSub_AddScaledValueSprites(s32 cnt, s32 row, u8 *arr, s32 kind)
{
    s32 x, y;
    if (cnt == 0) return;
    x = cnt * 0xd8 / 100;
    y = row * 32 + 0x36;
    AuctionSub_QueueSprite(7, x + 0x14, y, 0, 1);
    switch (kind) {
    case 0:
        if (arr[0x12] != 0) AuctionSub_QueueSprite(arr[0x12], x + 0x14, y - 10, 0, 1);
        break;
    case 1:
        if (arr[0x13] != 0) AuctionSub_QueueSprite(arr[0x13], x + 0x14, y - 10, 0, 1);
        break;
    case 2:
        if (arr[0x14] != 0) AuctionSub_QueueSprite(arr[0x14], x + 0x14, y - 10, 0, 1);
        break;
    case 3:
        if (arr[0x15] != 0) AuctionSub_QueueSprite(arr[0x15], x + 0x14, y - 10, 0, 1);
        break;
    case 4:
        if (arr[0x16] != 0) AuctionSub_QueueSprite(arr[0x16], x + 0x14, y - 10, 0, 1);
        break;
    case 5:
        if (arr[0x17] != 0) AuctionSub_QueueSprite(arr[0x17], x + 0x14, y - 10, 0, 1);
        break;
    case 6:
        if (arr[0x18] != 0) AuctionSub_QueueSprite(arr[0x18], x + 0x14, y - 10, 0, 1);
        break;
    case 7:
        if (arr[0x19] != 0) AuctionSub_QueueSprite(arr[0x19], x + 0x14, y - 10, 0, 1);
        break;
    }
}
