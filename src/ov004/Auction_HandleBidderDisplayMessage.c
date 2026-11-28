#include "types.h"

typedef struct { u32 a; u8 *p; u8 *runtime; } AuctionBidderDisplayGlobalAccess;
typedef struct { s8 active; u8 pad[3]; s32 xFixed, velocityFixed, delay; } AuctionBidderMotionNodeAccess;
typedef struct { u32 slotValueAddresses[4]; s8 active; u8 pad11; s8 settledCount; u8 pad13[5]; AuctionBidderMotionNodeAccess motionNodes[16]; } AuctionBidderDisplayEntryAccess;
extern AuctionBidderDisplayGlobalAccess (gAuction);
extern s8 (gAuctionBidderSlotTransferCounts[]);
extern s8 (gAuctionSelectedAreaId[]);
extern u8 *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, s32 layoutId, void *parentObject);
extern u8 *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiObj_SetRect(void *self, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(void *self);
extern void UiObj_SaveRenderCounters(void *self);
extern void UiObj_RestoreRenderCounters(void *self);
extern s32 Stub_ReturnZero(void *self, s32 a);
extern void Auction_PlaySound(s32 encodedSoundId);
extern void Auction_DrawDecimalDigits(u8 *self, s16 x, s32 y, u32 depthOffset, s32 value, s32 useAlternateDigitSet);
extern void Auction_DrawSlotAtlasCell(u8 *self, s32 x, s32 y, u32 depthOffset, s32 atlasCellIndex);
extern void Auction_DrawNextPointIndicationTexture(u8 *self, s32 x, s32 y, s32 depthOffset);
extern void Auction_DrawNextPointIndication2Texture(u8 *self, s32 x, s32 y, s32 depthOffset);
extern void Auction_DrawProgressGauge(u8 *self);
extern void Auction_DrawProgressThresholdRectPair(int horizontalPositionPercent, int rectangleId, u8 *window, int baselineY, int horizontalSpanPixels, int f, int depthOffset);
extern void UiTexture_DrawFullTexture(u32 texture, s32 x, s32 y, s32 depthOffset, s32 paletteIndex, s32 polygonId, s32 alpha, u32 renderContext);

#define Q (gAuction.runtime)
#define W32(o) (*(s32 *)(Q + (o)))

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
s32 Auction_HandleBidderDisplayMessage(u8 *window, s32 *message)
{
    s32 displayIndex;
    s32 rowYFixed;
    s32 extraSlotCount;
    s32 extraSlotEndX;
    s32 extraSlotRowY;
    s32 slotInfoX;
    s32 rowY;
    s32 z; /* matching aid: always 0 where read (the ROM passes 1000); its
              def only adds one live value to the first schedule. Not
              set on every path in C; a second def breaks the match. */
    switch (*message) {
    case 1: {
        u8 *layoutRecord;
        u32 layoutHandle = *(u32 *)(Q + 0x24);
        u8 *anchorElement;
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(window + 0x24, layoutHandle, 0, window);
        }
        anchorElement = UiElement_FindById(window + 0x24, 0x1e);
        *(s32 *)(Q + 0x9a4) = *(s16 *)(anchorElement + 0xc);
        UiObj_SetRect(window, *(s16 *)(layoutRecord + 4), *(s16 *)(layoutRecord + 6), *(u16 *)(layoutRecord + 8), *(u16 *)(layoutRecord + 0xa));
        if (window != 0) window[0x6b] = 1;
        UiObj_ShowTree(window);
        break;
    }
    case 0xb: {
        if (*(u32 *)(Q + 0x40) != 0 && *(u32 *)(Q + 0x44) != 0) {
            displayIndex = 0;
            goto kc;
        kb:
            {
                AuctionBidderMotionNodeAccess *motionNodes;
                AuctionBidderDisplayEntryAccess *bidderEntry = (AuctionBidderDisplayEntryAccess *)(Q + 0x114) + displayIndex;
                AuctionBidderMotionNodeAccess *motionNode;
                s32 displayElementIndex;
                s32 xFixed;
                s32 renderItemCount;
                extraSlotCount = 0;
                if (bidderEntry->active == 0) goto kn;
                UiObj_SaveRenderCounters(window);
                renderItemCount = 0;
                displayElementIndex = 0;
                rowYFixed = (displayIndex * 0x1a + 0xe) << 12;
                xFixed = 0x24000;
                goto ac;
            ab:
                *(s32 *)(Q + renderItemCount * 8 + 0x7a4) = xFixed;
                xFixed += 0x6000;
                *(s8 *)(Q + renderItemCount * 8 + 0x7a8) = 0;
                renderItemCount++;
                displayElementIndex++;
            ac:
                if (displayElementIndex < bidderEntry->settledCount) goto ab;
                if (displayIndex == 0) {
                    s32 hasActiveNodes = 0;
                    displayElementIndex = 0;
                    goto fc;
                fb:
                    if (bidderEntry->motionNodes[displayElementIndex].active != 0) hasActiveNodes = 1;
                    displayElementIndex++;
                fc:
                    if (displayElementIndex < 0x10) goto fb;
                    if (hasActiveNodes == 0) {
                        s32 nextExtraXFixed = xFixed;
                        s8 extraCountFromTable;
                        extraCountFromTable = gAuctionBidderSlotTransferCounts[W32(0x68)];
                        if (extraCountFromTable != 0) {
                            displayElementIndex = 0;
                            goto bc;
                        bb:
                            displayElementIndex++;
                            *(s32 *)(Q + renderItemCount * 8 + 0x7a4) = nextExtraXFixed;
                            nextExtraXFixed += 0x6000;
                            *(s8 *)(Q + renderItemCount * 8 + 0x7a8) = 1;
                            renderItemCount++;
                        bc:
                            if (displayElementIndex < extraCountFromTable) goto bb;
                            extraSlotCount = extraCountFromTable;
                            extraSlotEndX = nextExtraXFixed / 4096;
                            extraSlotRowY = rowYFixed / 4096;
                        }
                    }
                }
                if (W32(0x9a0) == 0) {
                    displayElementIndex = 0;
                    goto ic;
                ib:
                    {
                        motionNodes = bidderEntry->motionNodes;
                        motionNode = motionNodes + displayElementIndex;
                        if (motionNodes[displayElementIndex].active == 0) goto in;
                        if (motionNode->delay != 0) {
                            motionNode->delay = (s32)((u32)motionNode->delay - 1);
                            goto in;
                        }
                        if (xFixed < motionNode->xFixed) {
                            s32 acceleratedVelocityFixed = (s32)((u32)motionNode->velocityFixed + 0x200);
                            motionNode->velocityFixed = acceleratedVelocityFixed;
                            motionNode->xFixed = (s32)((u32)motionNode->xFixed - (u32)acceleratedVelocityFixed);
                        }
                        if (xFixed >= motionNode->xFixed) {
                            motionNode->xFixed = xFixed;
                            motionNode->active = 0;
                            bidderEntry->settledCount = bidderEntry->settledCount + 1;
                            if (W32(0x9f0) == 0) {
                                if (displayElementIndex == 0) Auction_PlaySound(0x8007);
                                else Auction_PlaySound(0x8008);
                            }
                        }
                        *(s32 *)(Q + renderItemCount * 8 + 0x7a4) = motionNode->xFixed;
                        *(s8 *)(Q + renderItemCount * 8 + 0x7a8) = 0;
                        renderItemCount++;
                    }
                in:
                    displayElementIndex++;
                ic:
                    if (displayElementIndex < 0x10) goto ib;
                }
                rowY = rowYFixed / 4096;
                Auction_DrawDecimalDigits(window, 0x1a, (s16)(rowY + 0xd), (s16)(displayIndex * 0xc8 + 0x64), bidderEntry->settledCount, 0);
                z = 0;
                if (displayIndex == 0 && extraSlotCount != 0 && W32(0x68) != 4) {
                    slotInfoX = extraSlotEndX;
                    if (slotInfoX >= 0xc0) {
                        slotInfoX -= 0x36;
                        Auction_DrawNextPointIndication2Texture(window, (s16)slotInfoX, (s16)extraSlotRowY, 0xfa0);
                    } else {
                        Auction_DrawNextPointIndicationTexture(window, (s16)slotInfoX, (s16)extraSlotRowY, 0xfa0);
                    }
                    Auction_DrawSlotAtlasCell(window, (s16)(slotInfoX + 0x10), (s16)(extraSlotRowY + 0x1d), 0xfa0, W32(0x68));
                    Auction_DrawDecimalDigits(window, (s16)(slotInfoX + 0x2c), (s16)(extraSlotRowY + 0x2c), 0x1388,
                                        **(u8 **)((u8 *)bidderEntry + W32(0x68) * 4), 0);
                }
                {
                    s32 nextExtraRenderSelector = 1;
                    displayElementIndex = 0;
                    goto mc;
                mb:
                    {
                        s32 renderSelector;
                        u8 *renderItemBase = Q + displayElementIndex * 8;
                        s32 extraSlotFlag;
                        u32 texture;
                        xFixed = *(s32 *)(renderItemBase + 0x7a4);
                        extraSlotFlag = *(s8 *)(renderItemBase + 0x7a8);
                        if (extraSlotFlag == 0) {
                            texture = *(u32 *)(Q + 0x40);
                            renderSelector = 0;
                        } else {
                            texture = *(u32 *)(Q + 0x44);
                            renderSelector = nextExtraRenderSelector;
                            nextExtraRenderSelector++;
                        }
                        UiTexture_DrawFullTexture(texture, (s16)(xFixed / 4096), (s16)rowY, 0, 0, (renderSelector + 1) & 0xff, 0x1f, *(u32 *)(window + 0x44));
                    }
                    displayElementIndex++;
                mc:
                    if (displayElementIndex < renderItemCount) goto mb;
                }
                UiObj_RestoreRenderCounters(window);
            }
        kn:
            displayIndex++;
        kc:
            if (displayIndex < 6) goto kb;
        }
        if (*(u32 *)(Q + 0x48) != 0) {
            displayIndex = 0;
            goto k2c;
        k2b:
            {
                u8 *runtimeBase = Q;
                s32 scheduledCounter = *(s32 *)(runtimeBase + displayIndex * 4 + 0xd0);
                if (scheduledCounter >= 0) {
                    s32 markerX = *(s32 *)(runtimeBase + 0x9a4) - 8 + (s32)((u32)scheduledCounter * 0xd1) / *(s32 *)(runtimeBase + 0x64);
                    UiTexture_DrawFullTexture(*(u32 *)(runtimeBase + 0x48), (s16)markerX, 0xa9, (s16)(z + 1000), 0, 1, 0x1f, *(u32 *)(window + 0x44));
                }
            }
            displayIndex++;
        k2c:
            if (displayIndex < 8) goto k2b;
        }
        Auction_DrawProgressGauge(window);
        {
            u8 *progressRecord = *(u8 **)(Q + 0x954) + gAuctionSelectedAreaId[0] * 0x1c;
            Auction_DrawProgressThresholdRectPair(progressRecord[0xa], progressRecord[0x12], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0xb], progressRecord[0x13], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0xc], progressRecord[0x14], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0xd], progressRecord[0x15], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0xe], progressRecord[0x16], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0xf], progressRecord[0x17], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0x10], progressRecord[0x18], window, 0xb2, 0xd1, 0xd, 0x1388);
            Auction_DrawProgressThresholdRectPair(progressRecord[0x11], progressRecord[0x19], window, 0xb2, 0xd1, 0xd, 0x1388);
        }
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
