#include "auction_state.h"

extern AuctionControl gAuction;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiObj_RestoreRenderCounters(void *self);
extern void UiTexture_DrawTexturedQuad(u32 texture, void *drawParameters, u32 drawContext, s32 refreshScaledModulation);

typedef struct {
    u32 a;
    u32 depthValue;
    u16 positionX, positionY, width, height, textureStartS, textureStartT, textureWidth, textureHeight, colorBgr555;
    u8 polygonId, polygonAlpha, colorIntensity, paletteBankIndex;
} UiTextureQuadDrawParameters;

void Auction_DrawDecimalDigits(u8 *self, s16 x, s32 y, u32 depthValue, s32 value, s32 flag)
{
    UiTextureQuadDrawParameters drawParameters;
    s32 digits[16];
    u32 drawContext;
    s32 cnt;
    s32 digitIndex;
    s32 glyphBase;
    s32 remainingValue;

    remainingValue = value;
    if (gAuction.runtime->textures[3] == 0) return;
    cnt = 0;
    for (;;) {
        digits[cnt] = (u8)(remainingValue % 10);
        remainingValue = remainingValue / 10;
        if (remainingValue == 0) break;
        cnt++;
    }
    glyphBase = 1;
    digitIndex = 0;
    if (flag != 0) glyphBase = 11;
    drawContext = *(u32 *)(self + 0x44);
    MI_CpuFill8(&drawParameters, 0, 0x20);
    drawParameters.depthValue = depthValue;
    drawParameters.positionY = y;
    drawParameters.polygonAlpha = 0x1f;
    drawParameters.colorIntensity = 0x1f;
    drawParameters.colorBgr555 = 0x7fff;
    drawParameters.polygonId = 1;
    drawParameters.textureWidth = 8;
    drawParameters.textureHeight = 8;
    drawParameters.width = 8;
    drawParameters.height = 8;
    do {
        s32 glyphTexelOffset = (glyphBase + digits[digitIndex]) * 8;
        drawParameters.textureStartS = glyphTexelOffset & 0x3f;
        drawParameters.textureStartT = (glyphTexelOffset / 64) * 8;
        drawParameters.positionX = x;
        UiObj_RestoreRenderCounters(self);
        UiTexture_DrawTexturedQuad(gAuction.runtime->textures[3], &drawParameters, drawContext, 1);
        x = (s16)(x - 8);
        digitIndex++;
        cnt--;
    } while (cnt >= 0);
}
