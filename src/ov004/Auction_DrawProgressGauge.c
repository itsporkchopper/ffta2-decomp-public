#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
extern u8 *gAuction[];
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
    u8 *auctionRuntime;
    s32 progressThresholdIndex;

    auctionRuntime = gAuction[2];
    if (*(u32 *)(auctionRuntime + 0x50) == 0) return;
    r6 = *(s32 *)(auctionRuntime + 0x60);
    gaugeWidth = _s32_div_f((s32)((u32)r6 * 0xd1), *(s32 *)(auctionRuntime + 0x64));
    if (gaugeWidth == 0) return;
    auctionRuntime = gAuction[2];
    if (gaugeWidth > 0xd1) gaugeWidth = 0xd1;
    progressThresholdIndex = *(s8 *)(auctionRuntime + 0x96d);
    gaugeX = *(s32 *)(auctionRuntime + 0x9a4);
    if (progressThresholdIndex == 0) {
        thresholdIntervalSpan = *(s32 *)(auctionRuntime + 0xf0);
    } else {
        s32 previousThreshold = *(s32 *)(auctionRuntime + (progressThresholdIndex - 1) * 4 + 0xf0);
        s32 currentThreshold = *(s32 *)(auctionRuntime + progressThresholdIndex * 4 + 0xf0);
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
        s32 m;
        s32 textureStartS;
        s32 textureStartT;
        s32 depthValue;
        u16 quadWidth;
        u16 quadHeight;
        u16 quadColorBgr555;
        s32 quadY;
        textureStartS = 10;
        m = 0x1f;
        quadWidth = gaugeWidth + 1;
        drawParameters.textureStartS = textureStartS;
        quadHeight = (u32)r6 * 2 + 4;
        drawParameters.polygonAlpha = m;
        quadY = 0xb5u - (u32)r6;
        textureStartT = 5;
        depthValue = 0;
        drawParameters.textureStartT = textureStartT;
        one = 1;
        drawParameters.colorIntensity = m;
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
    UiTexture_DrawTexturedQuad(*(u32 *)(gAuction[2] + 0x50), &drawParameters, *(u32 *)(window + 0x44), 1);
}
