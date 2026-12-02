#include "auction_state.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
extern AuctionControl gAuction;
extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern u16 UiColor_Get(u32 colorIndex);
extern void Auction_BlendPackedColors(u16 *firstColors, u16 *secondColors, u16 *colorsOut, s32 secondColorWeightQ8, s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern void UiTexture_DrawTexturedQuad(u32 textureAddress, void *drawParameters, u32 drawContextAddress, s32 refreshScaledModulation);

typedef struct {
    u32 paletteSlotIndex;
    u32 depthValue;
    u16 positionX, positionY, width, height, textureStartS, textureStartT, textureWidth, textureHeight, colorBgr555;
    u8 polygonId, polygonAlpha, colorIntensity, paletteBankIndex;
} AuctionProgressGaugeQuadParameters;

void Auction_DrawProgressGauge(u8 *window)
{
    u16 gaugeColorBgr555, endColorBgr555, startColorBgr555;
    AuctionProgressGaugeQuadParameters drawParameters;
    s32 gaugeWidth, gaugeX, r6, thresholdIntervalSpan;
    AuctionRuntime *auctionRuntime;
    s32 progressThresholdIndex;

    auctionRuntime = gAuction.runtime;
    if (auctionRuntime->textures[4] == 0) return;
    r6 = auctionRuntime->progressCounter;
    gaugeWidth = _s32_div_f((s32)((u32)r6 * 0xd1), auctionRuntime->roundLength);
    if (gaugeWidth == 0) return;
    auctionRuntime = gAuction.runtime;
    if (gaugeWidth > 0xd1) gaugeWidth = 0xd1;
    progressThresholdIndex = auctionRuntime->progressThresholdIndex;
    gaugeX = auctionRuntime->gaugeX;
    if (progressThresholdIndex == 0) {
        thresholdIntervalSpan = auctionRuntime->roundTickThresholds[0];
    } else {
        s32 previousThreshold = auctionRuntime->roundTickThresholds[progressThresholdIndex - 1];
        s32 currentThreshold = auctionRuntime->roundTickThresholds[progressThresholdIndex];
        r6 = (s32)((u32)r6 - (u32)previousThreshold);
        thresholdIntervalSpan = (s32)((u32)currentThreshold - (u32)previousThreshold);
    }
    startColorBgr555 = UiColor_Get(0x20);
    endColorBgr555 = UiColor_Get(0x21);
    Auction_BlendPackedColors(&startColorBgr555, &endColorBgr555, &gaugeColorBgr555, _s32_div_f((s32)((u32)r6 << 8), thresholdIntervalSpan), 2);
    r6 = _s32_div_f((s32)((u32)r6 * 5), thresholdIntervalSpan);
    if (r6 > 5) r6 = 5;
    MI_CpuFill8(&drawParameters, 0, 0x20);
    {
        u16 one;
        s32 fullIntensity;
        s32 textureStartS;
        s32 textureStartT;
        s32 depthValue;
        u16 quadWidth;
        u16 quadHeight;
        u16 quadColorBgr555;
        s32 quadY;
        textureStartS = 10;
        fullIntensity = 0x1f;
        quadWidth = gaugeWidth + 1;
        drawParameters.textureStartS = textureStartS;
        quadHeight = (u32)r6 * 2 + 4;
        drawParameters.polygonAlpha = fullIntensity;
        quadY = 0xb5u - (u32)r6;
        textureStartT = 5;
        depthValue = 0;
        drawParameters.textureStartT = textureStartT;
        one = 1;
        drawParameters.colorIntensity = fullIntensity;
        drawParameters.width = quadWidth;
        quadColorBgr555 = gaugeColorBgr555;
        drawParameters.textureWidth = one;
        drawParameters.textureHeight = one;
        drawParameters.height = quadHeight;
        drawParameters.positionX = gaugeX;
        drawParameters.positionY = quadY;
        drawParameters.depthValue = depthValue;
        drawParameters.polygonId = one;
        drawParameters.colorBgr555 = quadColorBgr555;
    }
    UiTexture_DrawTexturedQuad(gAuction.runtime->textures[4], &drawParameters, *(u32 *)(window + 0x44), 1);
}
