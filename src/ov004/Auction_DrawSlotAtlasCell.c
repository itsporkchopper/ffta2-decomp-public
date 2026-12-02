#include "auction_state.h"
#pragma opt_lifetimes off

extern AuctionControl gAuction;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiTexture_DrawTexturedQuad(u32 texture, void *drawParameters, u32 drawContext, s32 flag);

typedef struct {
    u32 a;
    u32 depthValue;
    u16 positionX, positionY, width, height, textureStartS, textureStartT, textureWidth, textureHeight, colorBgr555;
    u8 polygonId, polygonAlpha, colorIntensity, paletteBankIndex;
} UiTextureQuadDrawParameters;

void Auction_DrawSlotAtlasCell(u8 *self, s32 x, s32 y, u32 depthOffset, s32 cellIndex)
{
    UiTextureQuadDrawParameters drawParameters;
    u32 drawContext;
    if (gAuction.runtime->textures[3] == 0) return;
    drawContext = *(u32 *)(self + 0x44);
    MI_CpuFill8(&drawParameters, 0, 0x20);
    drawParameters.polygonAlpha = 0x1f;
    drawParameters.colorIntensity = 0x1f;
    drawParameters.colorBgr555 = 0x7fff;
    drawParameters.polygonId = 1;
    drawParameters.textureStartT = 0x20;
    drawParameters.textureStartS = (u32)cellIndex * 0x18;
    drawParameters.textureWidth = 0x18;
    drawParameters.textureHeight = 0x18;
    drawParameters.width = 0x18;
    drawParameters.height = 0x18;
    drawParameters.positionX = x;
    drawParameters.positionY = y;
    drawParameters.depthValue = depthOffset;
    UiTexture_DrawTexturedQuad(gAuction.runtime->textures[3], &drawParameters, drawContext, 1);
}
