#include "auction_state.h"

extern AuctionControl gAuction;
extern void UiTexture_DrawFullTexture(u32 texture, s32 positionX, s32 positionY, s32 depthValue, s32 paletteSlotIndex, s32 polygonId, s32 polygonAlpha, u32 drawContext);

void Auction_DrawNextPointIndication2Texture(u8 *self, s32 a, s32 b, s32 depthOffset)
{
    u32 texture = gAuction.runtime->textures[6];
    if (texture == 0) return;
    UiTexture_DrawFullTexture(texture, a, b, depthOffset, 0, 1, 0x1f, *(u32 *)(self + 0x44));
}
