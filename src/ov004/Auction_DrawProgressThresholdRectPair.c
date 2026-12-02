#include "auction_state.h"
#pragma opt_propagation off

extern AuctionControl gAuction;
extern void UiTexture_DrawIndexedRect(u32, int, int, s16, s16, int, int, int);

void Auction_DrawProgressThresholdRectPair(int horizontalPositionPercent, int rectangleId, u8 *window, int baselineY, int horizontalSpanPixels, int f, int depthOffset)
{
    int t, rectX; s16 firstRectY; int gg; u8 *auctionState;
    if (horizontalPositionPercent == 0 || rectangleId == 0) return;
    auctionState = ((u8 *)gAuction.runtime);
    t = horizontalPositionPercent * horizontalSpanPixels;
    firstRectY = baselineY - 0x15;
    gg = depthOffset;
    rectX = *(int *)(auctionState + 0x9a4) - 13 + t / 100;
    UiTexture_DrawIndexedRect(*(u32 *)(auctionState + 0x30), 0, 0, rectX - 3, firstRectY, gg, 0, *(int *)(window + 0x44));
    UiTexture_DrawIndexedRect(gAuction.runtime->foundation4BitTexture, rectangleId, 0, rectX + 1, baselineY - 0xe, gg, 0, *(int *)(window + 0x44));
}