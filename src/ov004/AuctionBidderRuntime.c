#include "task.h"
#include "auction_state.h"
#include "ui_object.h"
#include "save_data.h"
#include "script_vm.h"
extern AuctionControl gAuction;
extern const s8 gAuctionBidderSlotTransferCounts[];
extern u8 gAuctionFirstBidderSlotValue0[][8];
extern u8 gAuctionFirstBidderSlotValue0Snapshot[][8];
extern u8 gAuctionFirstBidderSlotValue1[][8];
extern u8 gAuctionFirstBidderSlotValue1Snapshot[][8];
extern u8 gAuctionFirstBidderSlotValue2[][8];
extern u8 gAuctionFirstBidderSlotValue2Snapshot[][8];
extern u8 gAuctionFirstBidderSlotValue3[][8];
extern u8 gAuctionFirstBidderSlotValue3Snapshot[][8];

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, s32 layoutId, void *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiObj_SetRect(void *window, s32 x, s32 y, u32 width, u32 height);
extern s32 Mem_Free(s32 allocationAddress);
extern u32 FileEntry_GetSize(void *fileEntry);
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 unused, s32 fromFront);
extern s32 UiTexture_AddPaletteFromMemory(void *texture, s32 paletteDataAddress, s32 paletteByteCount);

#pragma push
extern s8 (gAuctionSelectedAreaId[]);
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
        UiLayoutHeader *layoutRecord;
        u32 layoutHandle = gAuction.runtime->layoutResource;
        UiElement *anchorElement;
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutHandle, 0, window);
        }
        anchorElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x1e);
        gAuction.runtime->gaugeX = anchorElement->x;
        UiObj_SetRect(window, layoutRecord->originX, layoutRecord->originY, layoutRecord->width, layoutRecord->height);
        if (window != 0) window[0x6b] = 1;
        UiObj_ShowTree(window);
        break;
    }
    case 0xb: {
        if (gAuction.runtime->textures[0] != 0 && gAuction.runtime->textures[1] != 0) {
            displayIndex = 0;
            goto kc;
        kb:
            {
                AuctionBidderMotionNode *motionNodes;
                AuctionBidderEntry *bidderEntry = gAuction.runtime->bidders + displayIndex;
                AuctionBidderMotionNode *motionNode;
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
                gAuction.runtime->renderItems[renderItemCount].xFixed = xFixed;
                xFixed += 0x6000;
                gAuction.runtime->renderItems[renderItemCount].isExtraSlot = 0;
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
                        extraCountFromTable = gAuctionBidderSlotTransferCounts[gAuction.runtime->bidderSelectedSlots[0]];
                        if (extraCountFromTable != 0) {
                            displayElementIndex = 0;
                            goto bc;
                        bb:
                            displayElementIndex++;
                            gAuction.runtime->renderItems[renderItemCount].xFixed = nextExtraXFixed;
                            nextExtraXFixed += 0x6000;
                            gAuction.runtime->renderItems[renderItemCount].isExtraSlot = 1;
                            renderItemCount++;
                        bc:
                            if (displayElementIndex < extraCountFromTable) goto bb;
                            extraSlotCount = extraCountFromTable;
                            extraSlotEndX = nextExtraXFixed / 4096;
                            extraSlotRowY = rowYFixed / 4096;
                        }
                    }
                }
                if (gAuction.runtime->unk_09a0 == 0) {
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
                            if (gAuction.runtime->roundExitChoice == 0) {
                                if (displayElementIndex == 0) Auction_PlaySound(0x8007);
                                else Auction_PlaySound(0x8008);
                            }
                        }
                        gAuction.runtime->renderItems[renderItemCount].xFixed = motionNode->xFixed;
                        gAuction.runtime->renderItems[renderItemCount].isExtraSlot = 0;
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
                if (displayIndex == 0 && extraSlotCount != 0 && gAuction.runtime->bidderSelectedSlots[0] != 4) {
                    slotInfoX = extraSlotEndX;
                    if (slotInfoX >= 0xc0) {
                        slotInfoX -= 0x36;
                        Auction_DrawNextPointIndication2Texture(window, (s16)slotInfoX, (s16)extraSlotRowY, 0xfa0);
                    } else {
                        Auction_DrawNextPointIndicationTexture(window, (s16)slotInfoX, (s16)extraSlotRowY, 0xfa0);
                    }
                    Auction_DrawSlotAtlasCell(window, (s16)(slotInfoX + 0x10), (s16)(extraSlotRowY + 0x1d), 0xfa0, gAuction.runtime->bidderSelectedSlots[0]);
                    Auction_DrawDecimalDigits(window, (s16)(slotInfoX + 0x2c), (s16)(extraSlotRowY + 0x2c), 0x1388,
                                        *bidderEntry->slotValues[gAuction.runtime->bidderSelectedSlots[0]], 0);
                }
                {
                    s32 nextExtraRenderSelector = 1;
                    displayElementIndex = 0;
                    goto mc;
                mb:
                    {
                        s32 renderSelector;
                        s32 extraSlotFlag;
                        u32 texture;
                        xFixed = gAuction.runtime->renderItems[displayElementIndex].xFixed;
                        extraSlotFlag = gAuction.runtime->renderItems[displayElementIndex].isExtraSlot;
                        if (extraSlotFlag == 0) {
                            texture = gAuction.runtime->textures[0];
                            renderSelector = 0;
                        } else {
                            texture = gAuction.runtime->textures[1];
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
        if (gAuction.runtime->textures[2] != 0) {
            displayIndex = 0;
            goto k2c;
        k2b:
            {
                AuctionRuntime *runtimeBase = gAuction.runtime;
                s32 scheduledCounter = runtimeBase->scaledProgressThresholds[displayIndex];
                if (scheduledCounter >= 0) {
                    s32 markerX = runtimeBase->gaugeX - 8 + (s32)((u32)scheduledCounter * 0xd1) / runtimeBase->roundLength;
                    UiTexture_DrawFullTexture(runtimeBase->textures[2], (s16)markerX, 0xa9, (s16)(z + 1000), 0, 1, 0x1f, *(u32 *)(window + 0x44));
                }
            }
            displayIndex++;
        k2c:
            if (displayIndex < 8) goto k2b;
        }
        Auction_DrawProgressGauge(window);
        {
            u8 *progressRecord = gAuction.runtime->groupRecords + gAuctionSelectedAreaId[0] * 0x1c;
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

#pragma pop

extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern void UiObj_SetVisible(void *self, s32 visibilityValue);

typedef struct {
    UiObj base;
    s8 blinkFrameCounter;
    s8 blinkPhase;
} AuctionBlinkIndicatorWindow;

s32 Auction_HandleBlinkIndicatorMessage(AuctionBlinkIndicatorWindow *self, s32 *msg)
{
    switch (*msg) {
    case 1: {
        UiLayoutHeader *layoutRecord;
        u32 layoutResource = gAuction.runtime->layoutResource;
        if (self == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(&self->base.elementStorage, layoutResource, 1, self);
        }
        UiObj_SetRect(self, layoutRecord->originX, layoutRecord->originY, layoutRecord->width, layoutRecord->height);
        self->blinkPhase = 0;
        self->blinkFrameCounter = 0;
        UiElement_SetVisibleWithChildren(UiElement_FindById(&self->base.elementStorage, 0), 1);
        UiElement_SetVisibleWithChildren(UiElement_FindById(&self->base.elementStorage, 7), 0);
        if (self != 0) self->base.renderDepthBase = 0x29cc;
        if (self != 0) self->base.treeSelector = 1;
        UiObj_ShowTree(self);
        UiObj_SetVisible(self, 0);
        break;
    }
    case 8:
        if (self->base.visible) {
            if (self->blinkFrameCounter < 0x18) self->blinkFrameCounter = self->blinkFrameCounter + 1;
            if (self->blinkFrameCounter >= 0x18) {
                self->blinkFrameCounter = 0;
                self->blinkPhase = self->blinkPhase ^ 1;
            }
            { s8 visible; void *blinkElement = UiElement_FindById(&self->base.elementStorage, 0); switch (self->blinkPhase) { default: visible = 0; break; case 0: visible = 1; }
            UiElement_SetVisibleWithChildren(blinkElement, visible); }
            UiElement_SetVisibleWithChildren(UiElement_FindById(&self->base.elementStorage, 7), self->blinkPhase != 0);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

extern void Auction_UpdateBlinkSprites(TaskRecord *task);
void Auction_UpdateScriptAndBlinkSprites(TaskRecord *task)
{
    AuctionRuntime *auctionState = gAuction.runtime;
    if (auctionState != 0 && auctionState->scriptVm != 0) {
        if (ScriptVm_ResumeAfterDelay(auctionState->scriptVm) == 0) {
            Mem_Free((s32)ScriptVm_Destroy(gAuction.runtime->scriptVm));
            gAuction.runtime->scriptVm = 0;
        }
    }
    Auction_UpdateBlinkSprites(task);
}

s32 Auction_ScaleProgressThresholdPercentage(s32 percentage)
{
    if (percentage == 0) return -1;
    return (percentage * gAuction.runtime->roundLength) / 100;
}

#pragma push
#pragma opt_lifetimes off


void Auction_LoadRecordProgressThresholds(s32 recordIndex)
{
    s32 thresholdCount;
    s32 thresholdPercentage;
    s32 thresholdIndex;
    u8 *record = gAuction.runtime->groupRecords + (u32)recordIndex * 0x1c;
    gAuction.runtime->roundLength = *(u16 *)(record + 8);
    gAuction.runtime->scaledProgressThresholds[0] = Auction_ScaleProgressThresholdPercentage(record[0xa]);
    gAuction.runtime->scaledProgressThresholds[1] = Auction_ScaleProgressThresholdPercentage(record[0xb]);
    gAuction.runtime->scaledProgressThresholds[2] = Auction_ScaleProgressThresholdPercentage(record[0xc]);
    gAuction.runtime->scaledProgressThresholds[3] = Auction_ScaleProgressThresholdPercentage(record[0xd]);
    gAuction.runtime->scaledProgressThresholds[4] = Auction_ScaleProgressThresholdPercentage(record[0xe]);
    gAuction.runtime->scaledProgressThresholds[5] = Auction_ScaleProgressThresholdPercentage(record[0xf]);
    gAuction.runtime->scaledProgressThresholds[6] = Auction_ScaleProgressThresholdPercentage(record[0x10]);
    gAuction.runtime->scaledProgressThresholds[7] = Auction_ScaleProgressThresholdPercentage(record[0x11]);
    gAuction.runtime->progressThresholdCount = 0;
    thresholdIndex = 0;
    goto c1;
b1:
    if (gAuction.runtime->scaledProgressThresholds[thresholdIndex] >= 0) gAuction.runtime->progressThresholdCount++;
    thresholdIndex++;
c1:
    if (thresholdIndex < 8) goto b1;
    thresholdIndex = 0;
    goto c2;
b2:
    gAuction.runtime->roundTickThresholds[thresholdIndex] = *(u16 *)(record + 8);
    thresholdIndex++;
c2:
    if (thresholdIndex < 9) goto b2;
    thresholdCount = 0;
    thresholdPercentage = record[0xa]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0xb]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0xc]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0xd]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0xe]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0xf]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0x10]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdPercentage = record[0x11]; if (thresholdPercentage != 0) gAuction.runtime->roundTickThresholds[thresholdCount++] = thresholdPercentage;
    thresholdIndex = 0;
    goto c3;
b3:
    gAuction.runtime->roundTickThresholds[thresholdIndex] = (*(u16 *)(record + 8) * gAuction.runtime->roundTickThresholds[thresholdIndex]) / 100;
    thresholdIndex++;
c3:
    if (thresholdIndex < thresholdCount) goto b3;
}
#pragma pop

s32 Auction_CountRecordProgressThresholds(s32 recordIndex)
{
    u8 *record;
    s32 thresholdCount = 0;
    record = gAuction.runtime->groupRecords + recordIndex * 0x1c;
    if (record[0xa]) thresholdCount++;
    if (record[0xb]) thresholdCount++;
    if (record[0xc]) thresholdCount++;
    if (record[0xd]) thresholdCount++;
    if (record[0xe]) thresholdCount++;
    if (record[0xf]) thresholdCount++;
    if (record[0x10]) thresholdCount++;
    if (record[0x11]) thresholdCount++;
    return thresholdCount;
}

s32 Auction_CountRemainingProgressThresholds(void)
{
    s32 pendingThresholdCount = 0;
    s32 pendingAreaIndex = 0;
    goto cond;
body:
    {
        s32 recordIndex = gAuction.runtime->pendingAreaIds[pendingAreaIndex];
        if (recordIndex != 0)
            pendingThresholdCount += Auction_CountRecordProgressThresholds(recordIndex);
    }
    pendingAreaIndex++;
cond:
    if (pendingAreaIndex < 5) goto body;
    return pendingThresholdCount + (gAuction.runtime->progressThresholdCount - gAuction.runtime->progressThresholdIndex);
}

extern const char *gAuctionResourceFileNames[];
extern char gAuctionLocalizedResourcePathFmt[];
extern const char gAuctionSharedResourcePathFmt[];
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *buf, const char *fmt, ...);
extern s32 FileEntry_Open(char *buf);
extern void FileEntry_StartRead(s32 entry, s32 destinationAddress, s32 byteCount);

s32 Auction_StartResourceRead(s32 resourceIndex, s32 *outFileHandle, s32 *outFileSize)
{
    char pathBuffer[0x40];
    s32 fileSize, readBuffer, fromFront, allocationSize;

    if ((u32)(resourceIndex - 6) <= 1) {
        OS_SPrintf(pathBuffer, gAuctionLocalizedResourcePathFmt, Language_GetResourceCode(), gAuctionResourceFileNames[resourceIndex]);
    } else {
        OS_SPrintf(pathBuffer, gAuctionSharedResourcePathFmt, gAuctionResourceFileNames[resourceIndex]);
    }
    *outFileHandle = FileEntry_Open(pathBuffer);
    fileSize = FileEntry_GetSize((void *)*outFileHandle);
    allocationSize = fileSize; fromFront = fileSize < 0 ? 0 : (allocationSize = fileSize, 1); if (allocationSize < 0) allocationSize = -allocationSize;
    readBuffer = (s32)Mem_AllocFromHeap(6, allocationSize, 3, fromFront);
    if (fileSize != 0) *outFileSize = fileSize;
    FileEntry_StartRead(*outFileHandle, readBuffer, fileSize);
    return readBuffer;
}

extern const char *gAuctionTextureNames[];
extern s32 UiTexture_CreateFromPixelBuffer(void *src, void *pixelData, u32 name, s32 d);
typedef struct { s16 a; s16 b; s8 c; u8 pad; s16 paletteByteCount; s32 pixelDataByteCount; u32 pad2; } AuctionTextureResourceView;
typedef struct { s16 a, b; s16 c; s8 d, e; } AuctionTextureFallbackBuffer;
s32 Auction_CreateTextureFromMemory(AuctionTextureResourceView *resource, s32 unused, u8 *paletteSlotOut, s32 textureNameIndex)
{
    u8 *paletteData;
    u32 textureNameAddress;
    s32 textureAddress;
    AuctionTextureFallbackBuffer textureParameters;
    textureParameters.a = 0;
    textureNameAddress = (u32)gAuctionTextureNames[textureNameIndex];
    textureParameters.b = resource->a;
    textureParameters.c = resource->b;
    textureParameters.d = resource->c;
    textureParameters.e = 1;
    paletteData = (u8 *)resource + 0x10;
    paletteData += resource->pixelDataByteCount;
    textureAddress = UiTexture_CreateFromPixelBuffer(&textureParameters, (u8 *)resource + 0x10, textureNameAddress, 1);
    *paletteSlotOut = UiTexture_AddPaletteFromMemory((void *)textureAddress, (s32)paletteData, resource->paletteByteCount);
    return textureAddress;
}

#pragma push
#pragma opt_lifetimes off
extern u8 gAuctionFirstBidderId[];
extern s32 Auction_GetBidderListCount(void);
#pragma opt_strength_reduction off
void Auction_InitializeBidderSlots(void)
{
    s32 slotValueIndex; s32 bidderIndex; s32 z1; s32 z2;
    bidderIndex = 0; z1 = 0; z2 = 0;
    goto c1;
b1:
    gAuction.runtime->bidders[bidderIndex].active = z1;
    slotValueIndex = z1;
    goto c3;
b3:
    { u8 *indexedStateBase = (u8 *)gAuction.runtime; indexedStateBase += bidderIndex * sizeof(AuctionBidderEntry); ((AuctionRuntime *)indexedStateBase)->bidders[0].slotDisabledFlags[slotValueIndex] = z2; }
    slotValueIndex++;
c3:
    if (slotValueIndex <= 3) goto b3;
    bidderIndex++;
c1:
    if (bidderIndex < 6) goto b1;
    bidderIndex = 0;
    goto c2;
b2:
    gAuction.runtime->bidders[bidderIndex].active = 1;
    gAuction.runtime->bidders[bidderIndex].selectedSlotIndex = 4;
    gAuction.runtime->bidders[bidderIndex].bidderId = gAuctionFirstBidderId[bidderIndex];
    gAuction.runtime->bidders[bidderIndex].settledCount = z1;
    gAuction.runtime->bidders[bidderIndex].slotValues[0] = &gAuctionFirstBidderSlotValue0[bidderIndex][0];
    gAuction.runtime->bidders[bidderIndex].slotValues[1] = &gAuctionFirstBidderSlotValue0[bidderIndex][1];
    gAuction.runtime->bidders[bidderIndex].slotValues[2] = &gAuctionFirstBidderSlotValue0[bidderIndex][2];
    gAuction.runtime->bidders[bidderIndex].slotValues[3] = &gAuctionFirstBidderSlotValue0[bidderIndex][3];
    bidderIndex++;
c2:
    if (bidderIndex < Auction_GetBidderListCount()) goto b2;
}
#pragma opt_strength_reduction reset

#pragma pop

void Auction_SnapshotBidderSlotValues(void)
{
    s32 bidderIndex = 0;
    goto cond;
body:
    ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue0Snapshot)[bidderIndex][0] = ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue0)[bidderIndex][0];
    ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue1Snapshot)[bidderIndex][0] = ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue1)[bidderIndex][0];
    ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue2Snapshot)[bidderIndex][0] = ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue2)[bidderIndex][0];
    ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue3Snapshot)[bidderIndex][0] = ((volatile u8 (*)[8])gAuctionFirstBidderSlotValue3)[bidderIndex][0];
    bidderIndex++;
cond:
    if (bidderIndex < Auction_GetBidderListCount()) goto body;
}

s32 Auction_HaveBidderSlotValuesChanged(void)
{
    s32 bidderIndex = 0;
    goto cond;
body:
    if (gAuctionFirstBidderSlotValue0Snapshot[bidderIndex][0] != gAuctionFirstBidderSlotValue0[bidderIndex][0]) return 1;
    if (gAuctionFirstBidderSlotValue1Snapshot[bidderIndex][0] != gAuctionFirstBidderSlotValue1[bidderIndex][0]) return 1;
    if (gAuctionFirstBidderSlotValue2Snapshot[bidderIndex][0] != gAuctionFirstBidderSlotValue2[bidderIndex][0]) return 1;
    if (gAuctionFirstBidderSlotValue3Snapshot[bidderIndex][0] != gAuctionFirstBidderSlotValue3[bidderIndex][0]) return 1;
    bidderIndex++;
cond:
    if (bidderIndex < Auction_GetBidderListCount()) goto body;
    return 0;
}

void Auction_WriteFourTileGlyph(u16 *tilemap, s32 x, s32 y, s32 tile, s32 paletteIndex)
{
    u16 *tileCells; s32 tileOffset, firstTile, paletteBits;
    tileOffset = x + y * 32;
    firstTile = tile * 4 + 0x300;
    paletteBits = paletteIndex << 12;
    tileCells = tilemap + tileOffset;
    tileCells[0] = firstTile | paletteBits;
    tileCells[1] = (firstTile + 1) | paletteBits;
    tileCells[0x20] = (firstTile + 2) | paletteBits;
    tileCells[0x21] = (firstTile + 3) | paletteBits;
}

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionResourceLoaderTaskPrefixView;
extern u8 gAuctionOutcomeSequencePending;
extern u32 gUiWindowSharedHelpLayoutResource;

extern u8 gAuctionWinSys1TextureNameStorage[], gAuctionWinSys3TextureNameStorage[], gAuctionWinSys2TextureNameStorage[], gAuctionWinMiskTextureNameStorage[];
extern u8 gAuctionWinTitleTextureNameStorage[], gAuctionComSignalTextureNameStorage[], gAuctionComFigureTextureNameStorage[], gAuctionFoundationTextureNameStorage[];
extern u8 gAuctionMiniWorldBackTextureName[], gAuctionMiniWorldGraTextureNameStorage[], gAuctionFoundation4BitTextureName[], gAuctionIconTextureNameStorage[];
extern u8 gAuctionLayoutName[], gAuctionMiniMapLayoutNameStorage[], gAuctionSysResourceName[], gAuctionHelpLayoutNameStorage[];
extern u8 gAuctionSsNotRulePalettePath[], gAuctionSsNotRuleSelPalettePath[], gAuctionSsRulePalettePath[], gAuctionSsRuleSelPalettePath[];
extern u8 gAuctionGaugePalettePath[], gAuctionScriptEntryEmptyArgFormatStorage[];

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32 chunkByteCount);
extern void Graphics_ConfigureDisplayLayout(s32 layoutMode);
extern void GraphicsHeap_Init(s32 layoutMode);
extern void Scene_InitializeUiResources(s32 sceneMode);
extern void Efx_InitializeSceneRuntime(void);
extern void MenuGraphics_ResetSubDisplay(void);
extern void Sound_RequestCommonBanks(s32 bankMask);
extern s32 Sound_FinishCommonBankLoads(s32 bankMask);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern u32 SaveData_GetByteVariable(s32 variableId);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Scene3D_SetupProjection(void);
extern void Efx_UpdateFrameTask(void);
extern void UiObj_UpdateRootTreesTask(void);
extern void UiObj_RenderOrthographicRootTreesTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern void Auction_BeginMainGraphicsLoad(s32 heapId);
extern void Auction_BeginAuxGraphicsLoad(s32 heapId);
extern void Auction_RequestSharedDataTables(void);
extern void Auction_FinishMainGraphicsLoads(void *task);
extern void Auction_FinishAuxGraphicsLoad(void *task);
extern s32 SystemData_PollLoads(void);
extern void FileEntry_Close(s32 fileEntryAddress);
extern u32 Auction_GetGroupRecord(s32 groupRecordIndex);
extern u32 Auction_GetBidderData(s32 bidderId);
extern u32 Auction_GetProgressCounterData(s32 counterRecordIndex);
extern u32 Auction_GetAssignmentCountWeights(s32 assignmentCount);
extern u32 Auction_GetActionChoiceData(s32 actionChoiceIndex);
extern u32 Auction_GetAssignmentGroupData(s32 assignmentGroupIndex);
extern s32 Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void Auction_InitializeMessageIds(s32 assignmentGroupIndex);
extern s32 UiResource_AreLoadsComplete(void);
extern u32 UiTexture_GetOrLoad(s32 loadContext, void *textureName, s32 pixelHeapSelector, s32 reservedPixelByteCount);
extern u32 UiLayout_Load(void *resourceName, s32 loadMode);
extern void UiDsl_InitLoadDescriptor(void *descriptor);
extern u32 UiDsl_SubmitLoadDescriptor(void *descriptor);
extern s32 FileEntry_OpenAndRead(void *path, s32 heapId);
extern s32 UiTexture_PollTransfers(u32 textureAddress, s32 b);
extern void Auction_LoadItemIconTileGraphics(void *task, s32 assignmentGroupIndex);
extern void UiTextPanel_AcquireGroup(void);
extern s32 Auction_HandleScriptCommand(void *vmContext, u32 id);

#define WAIT(c) for (;;) { if (c) break; ((AuctionResourceLoaderTaskPrefixView *)task)->yieldCallback(1); }

void Auction_InitializeRuntimeResources(u8 *task)
{
    struct { u32 loadContextAddress; u32 resourceNameAddress; u8 c, d, e, f; } dslLoadDescriptor;
    s32 chipTextureFileEntryAddress, secondChipTextureFileEntryAddress, scriptProgramFileEntry, pointSignTextureFileEntryAddress, figureTextureFileEntryAddress, fileHandle, firstLocalizedTextureFileHandle, secondLocalizedTextureFileHandle;
    s32 chipTextureFileSize, secondChipTextureFileSize, scriptProgramFileSize, sz5, pointSignTextureFileSize, figureTextureFileSize, localizedTextureFileSize;
    u8 chipTexturePaletteSlot, figureTexturePaletteSlot, secondChipTexturePaletteSlot, pointSignTexturePaletteSlot, st4, firstLocalizedTexturePaletteSlot, secondLocalizedTexturePaletteSlot;
    s32 chipTextureBuffer, secondChipTextureBuffer, pointSignTextureBuffer, scriptProgramBuffer;
    s32 notRulePaletteFileEntryAddress;
    s32 figureTextureBuffer, v5, v6, v7;
    s32 assignmentGroupIndex;
    u8 *groupBiasedSavedState;
    s32 assignmentAreaIndex;
    s32 copiedAreaCount;
    s32 scriptContextByteCount;
    s32 notRuleSelectedPaletteFileEntryAddress, r9;

    gAuctionOutcomeSequencePending = 1;
    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x40000);
    Graphics_ConfigureDisplayLayout(7);
    GraphicsHeap_Init(5);
    Scene_InitializeUiResources(5);
    Efx_InitializeSceneRuntime();
    MenuGraphics_ResetSubDisplay();
    Sound_RequestCommonBanks(8);
    WAIT(Sound_FinishCommonBankLoads(8));
    gAuction.runtime = Mem_AllocFromHeap(6, 0x8ef4, 3, 1);
    MI_CpuFill8(gAuction.runtime, 0, 0x8ef4);
    gAuction.runtime->savedAreaId = SaveData_GetByteVariable(0x16);
    gAuction.runtime->tasks[0] = Task_Create(6, (u32)Scene_UpdateUiTask, 0, 0xa9);
    gAuction.runtime->tasks[1] = Task_Create(6, (u32)Scene_DrawUiTask, 0, 0xad);
    gAuction.runtime->tasks[2] = Task_Create(6, (u32)GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    gAuction.runtime->tasks[3] = Task_Create(6, (u32)Scene3D_SetupProjection, 0, 0xab);
    gAuction.runtime->projectionTask = gAuction.runtime->tasks[3];
    gAuction.runtime->tasks[4] = Task_Create(6, (u32)Efx_UpdateFrameTask, 0, 0xa8);
    gAuction.runtime->effectUpdateTask = gAuction.runtime->tasks[4];
    gAuction.runtime->tasks[5] = Task_Create(6, (u32)UiObj_UpdateRootTreesTask, 0, 0xa6);
    gAuction.runtime->tasks[6] = Task_Create(6, (u32)UiObj_RenderOrthographicRootTreesTask, 0, 0xaa);
    gAuction.runtime->tasks[7] = Task_Create(6, (u32)Graphics_SubmitFrameCommandsTask, 0, 0xac);
    chipTextureBuffer = Auction_StartResourceRead(0, &chipTextureFileEntryAddress, &chipTextureFileSize);
    secondChipTextureBuffer = Auction_StartResourceRead(1, &secondChipTextureFileEntryAddress, &secondChipTextureFileSize);
    scriptProgramBuffer = Auction_StartResourceRead(2, &scriptProgramFileEntry, &scriptProgramFileSize);
    pointSignTextureBuffer = Auction_StartResourceRead(3, &pointSignTextureFileEntryAddress, &pointSignTextureFileSize);
    figureTextureBuffer = Auction_StartResourceRead(4, &figureTextureFileEntryAddress, &figureTextureFileSize);
    v5 = Auction_StartResourceRead(5, &fileHandle, &sz5);
    v6 = Auction_StartResourceRead(6, &firstLocalizedTextureFileHandle, &localizedTextureFileSize);
    v7 = Auction_StartResourceRead(7, &secondLocalizedTextureFileHandle, &localizedTextureFileSize);
    Auction_BeginMainGraphicsLoad(6);
    Auction_BeginAuxGraphicsLoad(6);
    Auction_RequestSharedDataTables();
    Auction_FinishMainGraphicsLoads(task);
    Auction_FinishAuxGraphicsLoad(task);
    for (;;) { if (FileEntry_AreAllDone() != 0 && SystemData_PollLoads() != 0) break; ((AuctionResourceLoaderTaskPrefixView *)task)->yieldCallback(1); }
    FileEntry_Close(chipTextureFileEntryAddress);
    FileEntry_Close(secondChipTextureFileEntryAddress);
    FileEntry_Close(scriptProgramFileEntry);
    FileEntry_Close(pointSignTextureFileEntryAddress);
    FileEntry_Close(figureTextureFileEntryAddress);
    FileEntry_Close(fileHandle);
    FileEntry_Close(firstLocalizedTextureFileHandle);
    FileEntry_Close(secondLocalizedTextureFileHandle);
    gAuction.runtime->groupRecords = Auction_GetGroupRecord(0);
    gAuction.runtime->bidderData = Auction_GetBidderData(0);
    gAuction.runtime->progressCounterData = Auction_GetProgressCounterData(0);
    gAuction.runtime->assignmentCountWeights = Auction_GetAssignmentCountWeights(0);
    gAuction.runtime->actionChoiceData = Auction_GetActionChoiceData(0);
    gAuction.runtime->assignmentGroupData = Auction_GetAssignmentGroupData(0);
    r9 = SaveData_GetByteVariable(0x16);
    assignmentGroupIndex = Auction_GetAssignmentGroupIndex(r9);
    {
        SaveAuctionState *savedAuctionStateAddress = Auction_GetSavedState();
        assignmentAreaIndex = 0;
        copiedAreaCount = 0;
        groupBiasedSavedState = (u8 *)savedAuctionStateAddress + assignmentGroupIndex * sizeof(savedAuctionStateAddress->groupLineupAreaIds[0]);
    }
    goto lc;
lb:
    r9 = ((SaveAuctionState *)(groupBiasedSavedState + assignmentAreaIndex))->groupLineupAreaIds[0][0]; /* groupLineupAreaIds[assignmentGroupIndex][assignmentAreaIndex] */
    if (r9 == 0) goto ld;
    gAuction.runtime->pendingAreaIds[copiedAreaCount] = r9;
    gAuction.runtime->assignmentAreaIds[copiedAreaCount] = r9;
    assignmentAreaIndex++;
    copiedAreaCount++;
lc:
    if (assignmentAreaIndex < 5) goto lb;
ld:
    gAuction.runtime->pendingAreaIds[copiedAreaCount] = r9;
    gAuction.runtime->assignmentAreaIds[copiedAreaCount] = r9;
    Auction_InitializeMessageIds(assignmentGroupIndex);
    gAuction.runtime->textures[0] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)chipTextureBuffer, chipTextureFileSize, &chipTexturePaletteSlot, 0);
    gAuction.runtime->textures[1] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)secondChipTextureBuffer, secondChipTextureFileSize, &secondChipTexturePaletteSlot, 1);
    gAuction.runtime->textures[2] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)pointSignTextureBuffer, pointSignTextureFileSize, &pointSignTexturePaletteSlot, 2);
    gAuction.runtime->textures[3] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)figureTextureBuffer, figureTextureFileSize, &figureTexturePaletteSlot, 3);
    gAuction.runtime->textures[4] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)v5, sz5, &st4, 4);
    gAuction.runtime->textures[5] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)v6, localizedTextureFileSize, &firstLocalizedTexturePaletteSlot, 5);
    gAuction.runtime->textures[6] = Auction_CreateTextureFromMemory((AuctionTextureResourceView *)v7, localizedTextureFileSize, &secondLocalizedTexturePaletteSlot, 6);
    WAIT(UiResource_AreLoadsComplete());
    Mem_Free(chipTextureBuffer);
    Mem_Free(secondChipTextureBuffer);
    Mem_Free(pointSignTextureBuffer);
    Mem_Free(figureTextureBuffer);
    Mem_Free(v5);
    Mem_Free(v6);
    Mem_Free(v7);
    UiTexture_GetOrLoad(0, gAuctionWinSys1TextureNameStorage, 2, 0);
    UiTexture_GetOrLoad(0, gAuctionWinSys3TextureNameStorage, 2, 0);
    UiTexture_GetOrLoad(0, gAuctionWinSys2TextureNameStorage, 2, 0);
    UiTexture_GetOrLoad(0, gAuctionWinMiskTextureNameStorage, 2, 0);
    UiTexture_GetOrLoad(0, gAuctionWinTitleTextureNameStorage, 2, 0);
    UiTexture_GetOrLoad(0, gAuctionComSignalTextureNameStorage, 1, 0);
    UiTexture_GetOrLoad(0, gAuctionComFigureTextureNameStorage, 1, 0);
    UiTexture_GetOrLoad(0, gAuctionFoundationTextureNameStorage, 2, 0);
    UiTexture_GetOrLoad(0, gAuctionMiniWorldBackTextureName, 2, 0);
    v5 = UiTexture_GetOrLoad(0, gAuctionMiniWorldGraTextureNameStorage, 1, 0);
    gAuction.runtime->foundation4BitTexture = UiTexture_GetOrLoad(0, gAuctionFoundation4BitTextureName, 1, 0);
    UiTexture_GetOrLoad(0, gAuctionIconTextureNameStorage, 3, 0);
    gAuction.runtime->layoutResource = UiLayout_Load(gAuctionLayoutName, 1);
    gAuction.runtime->miniMapLayoutResource = UiLayout_Load(gAuctionMiniMapLayoutNameStorage, 1);
    UiDsl_InitLoadDescriptor(&dslLoadDescriptor);
    dslLoadDescriptor.c = 1;
    dslLoadDescriptor.d = 1;
    dslLoadDescriptor.e = 3;
    dslLoadDescriptor.f = 2;
    dslLoadDescriptor.resourceNameAddress = (u32)gAuctionSysResourceName;
    gAuction.runtime->dslResource = UiDsl_SubmitLoadDescriptor(&dslLoadDescriptor);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gAuctionHelpLayoutNameStorage, 2);
    WAIT(UiResource_AreLoadsComplete());
    notRulePaletteFileEntryAddress = FileEntry_OpenAndRead(gAuctionSsNotRulePalettePath, 6);
    notRuleSelectedPaletteFileEntryAddress = FileEntry_OpenAndRead(gAuctionSsNotRuleSelPalettePath, 6);
    v6 = FileEntry_OpenAndRead(gAuctionSsRulePalettePath, 6);
    v7 = FileEntry_OpenAndRead(gAuctionSsRuleSelPalettePath, 6);
    r9 = FileEntry_OpenAndRead(gAuctionGaugePalettePath, 6);
    gAuction.runtime->palettes[0].data = *(s32 *)(notRulePaletteFileEntryAddress + 0x10);
    gAuction.runtime->palettes[0].byteCount = FileEntry_GetSize((void *)notRulePaletteFileEntryAddress);
    gAuction.runtime->palettes[1].data = *(s32 *)(notRuleSelectedPaletteFileEntryAddress + 0x10);
    gAuction.runtime->palettes[1].byteCount = FileEntry_GetSize((void *)notRuleSelectedPaletteFileEntryAddress);
    gAuction.runtime->palettes[2].data = *(s32 *)(v6 + 0x10);
    gAuction.runtime->palettes[2].byteCount = FileEntry_GetSize((void *)v6);
    gAuction.runtime->palettes[3].data = *(s32 *)(v7 + 0x10);
    gAuction.runtime->palettes[3].byteCount = FileEntry_GetSize((void *)v7);
    gAuction.runtime->palettes[4].data = *(s32 *)(r9 + 0x10);
    gAuction.runtime->palettes[4].byteCount = FileEntry_GetSize((void *)r9);
    WAIT(FileEntry_AreAllDone());
    FileEntry_Close(notRulePaletteFileEntryAddress);
    FileEntry_Close(notRuleSelectedPaletteFileEntryAddress);
    FileEntry_Close(v6);
    FileEntry_Close(v7);
    FileEntry_Close(r9);
    gAuction.runtime->areaPaletteBanks[0] = UiTexture_AddPaletteFromMemory((void *)v5, gAuction.runtime->palettes[0].data, gAuction.runtime->palettes[0].byteCount);
    gAuction.runtime->areaPaletteBanks[1] = UiTexture_AddPaletteFromMemory((void *)v5, gAuction.runtime->palettes[1].data, gAuction.runtime->palettes[1].byteCount);
    gAuction.runtime->areaPaletteBanks[2] = UiTexture_AddPaletteFromMemory((void *)v5, gAuction.runtime->palettes[2].data, gAuction.runtime->palettes[2].byteCount);
    gAuction.runtime->areaPaletteBanks[3] = UiTexture_AddPaletteFromMemory((void *)v5, gAuction.runtime->palettes[3].data, gAuction.runtime->palettes[3].byteCount);
    WAIT(UiTexture_PollTransfers(v5, 0));
    Mem_Free(gAuction.runtime->palettes[0].data);
    Mem_Free(gAuction.runtime->palettes[1].data);
    Mem_Free(gAuction.runtime->palettes[2].data);
    Mem_Free(gAuction.runtime->palettes[3].data);
    Auction_LoadItemIconTileGraphics(task, assignmentGroupIndex);
    scriptContextByteCount = ScriptVm_GetContextSizeForProgram((ScriptVmProgram *)scriptProgramBuffer, 0x400);
    { s32 allocateVmFromFront, vmAllocationByteCount; vmAllocationByteCount = scriptContextByteCount; allocateVmFromFront = scriptContextByteCount < 0 ? 0 : (vmAllocationByteCount = scriptContextByteCount, 1); if (vmAllocationByteCount < 0) vmAllocationByteCount = -vmAllocationByteCount; gAuction.runtime->scriptVm = Mem_AllocFromHeap(6, vmAllocationByteCount, 3, allocateVmFromFront); }
    MI_CpuFill8(gAuction.runtime->scriptVm, 0, scriptContextByteCount);
    ScriptVm_BindProgram(gAuction.runtime->scriptVm, (ScriptVmProgram *)scriptProgramBuffer, 0x400, Auction_HandleScriptCommand);
    ScriptVm_PrepareEntryCall(gAuction.runtime->scriptVm, (const char *)gAuctionScriptEntryEmptyArgFormatStorage);
    Task_SetPostCallback((TaskRecord *)task, Auction_UpdateScriptAndBlinkSprites);
    UiTextPanel_AcquireGroup();
    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x800);
}

#undef WAIT

extern void Auction_ReleaseMainGraphics(void);
extern void Auction_ReleaseAuxGraphics(void);
extern void UiTextPanel_ReleaseGroup(void);
extern int UiObj_TestRegistryAbsence(int);
extern void Sound_UnloadCommonBanks(int);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(u32);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void GraphicsHeap_Shutdown(void);

void Auction_ReleaseRuntimeResources(u32 *taskWords)
{
    Auction_ReleaseMainGraphics();
    Auction_ReleaseAuxGraphics();
    UiTextPanel_ReleaseGroup();
    for (;;) {
        if (UiObj_TestRegistryAbsence(0) != 0) break;
        ((void (*)(int))taskWords[3])(1);
    }
    Task_Kill(gAuction.runtime->tasks[0]);
    Task_Kill(gAuction.runtime->tasks[1]);
    Task_Kill(gAuction.runtime->tasks[2]);
    Task_Kill(gAuction.runtime->tasks[3]);
    Task_Kill(gAuction.runtime->tasks[4]);
    Task_Kill(gAuction.runtime->tasks[5]);
    Task_Kill(gAuction.runtime->tasks[6]);
    Task_Kill(gAuction.runtime->tasks[7]);
    Sound_UnloadCommonBanks(8);
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gAuction.runtime->layoutResource);
    UiResource_FreeLoadedData(gAuction.runtime->miniMapLayoutResource);
    UiResource_FreeLoadedData(gAuction.runtime->dslResource);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    if (gAuction.runtime->scriptVm != 0) {
        Mem_Free((s32)ScriptVm_Destroy(gAuction.runtime->scriptVm));
        gAuction.runtime->scriptVm = 0;
    }
    Mem_Free(gAuction.runtime->palettes[4].data);
    Mem_Free((u32)gAuction.runtime);
    gAuction.runtime = 0;
    GraphicsHeap_Shutdown();
}

#pragma push
#pragma opt_strength_reduction off
void Auction_BeginBidderSlotCountTransfer(int bidderIndex, int slotIndex)
{
    AuctionBidderEntry *bidderEntry = &gAuction.runtime->bidders[bidderIndex];
    int remainingTransferCount, activatedNodeCount, transferSlotIndex, slotValue;
    u8 *slotValueAddress;

    if ((u8)(s8)(slotIndex - 4) <= 1) {
        bidderEntry->selectedSlotIndex = 4;
        return;
    }
    if (bidderEntry->slotValues[slotIndex] == 0) return;
    if (bidderEntry->slotDisabledFlags[slotIndex] != 0) return;
    bidderEntry->selectedSlotIndex = slotIndex;
    remainingTransferCount = gAuctionBidderSlotTransferCounts[bidderEntry->selectedSlotIndex];
    if (bidderEntry->settledCount + remainingTransferCount >= 0x22) remainingTransferCount = 0x22 - bidderEntry->settledCount;
    if (remainingTransferCount == 0) return;
    slotValueAddress = bidderEntry->slotValues[bidderEntry->selectedSlotIndex];
    slotValue = *slotValueAddress;
    if (slotValue == 0) return;
    activatedNodeCount = 0;
    *slotValueAddress = slotValue - 1;
    bidderEntry->selectedSlotIndex = 4;
    transferSlotIndex = 0;
    goto cond;
body:
    if (bidderEntry->motionNodes[transferSlotIndex].active == 0) {
        bidderEntry->motionNodes[transferSlotIndex].active = 1;
        bidderEntry->motionNodes[transferSlotIndex].xFixed = 0x140000;
        bidderEntry->motionNodes[transferSlotIndex].delay = activatedNodeCount << 2;
        bidderEntry->motionNodes[transferSlotIndex].velocityFixed = 0;
        activatedNodeCount++;
        if (--remainingTransferCount == 0) return;
    }
    transferSlotIndex++;
cond:
    if (transferSlotIndex < 16) goto body;
}
#pragma pop

#pragma push
extern int Auction_GetBidderListCount(void);

#define SLOT(i) (gAuction.runtime->bidderSelectedSlots[i])

typedef struct { u8 pad[10]; u16 slotSelectionCounts[5]; } AuctionBidderCountTableAccess;
#define INC(n) selectionStatistics->slotSelectionCounts[n] += 1; if (selectionStatistics->slotSelectionCounts[n] > 0x3e7) selectionStatistics->slotSelectionCounts[n] = 0x3e7

#pragma opt_strength_reduction off
void Auction_ProcessBidderSlotSelections(AuctionBidderCountTableAccess *selectionStatistics)
{
    int bidderIndex;
    bidderIndex = 0;
    goto cond;
body:
    Auction_BeginBidderSlotCountTransfer(bidderIndex, (s8)SLOT(bidderIndex));
    if (bidderIndex == 0) {
        switch (SLOT(bidderIndex)) {
        case 0: INC(0); break;
        case 1: INC(1); break;
        case 2: INC(2); break;
        case 3: INC(3); break;
        case 4:
        case 5: INC(4); break;
        }
    }
    SLOT(bidderIndex) = 5;
    bidderIndex++;
cond:
    if (bidderIndex < Auction_GetBidderListCount()) goto body;
}

#undef INC
#undef SLOT
#pragma pop

void Auction_ApplyBidderSlotCountTransfer(int bidderIndex, int slotIndex)
{
    AuctionBidderEntry *bidderEntry = &gAuction.runtime->bidders[bidderIndex];
    int transferCount;
    u8 *slotValueAddress;

    if ((u8)(s8)(slotIndex - 4) <= 1) {
        bidderEntry->selectedSlotIndex = 4;
        return;
    }
    if (bidderEntry->slotValues[slotIndex] == 0) return;
    if (bidderEntry->slotDisabledFlags[slotIndex] != 0) return;
    bidderEntry->selectedSlotIndex = slotIndex;
    transferCount = gAuctionBidderSlotTransferCounts[bidderEntry->selectedSlotIndex];
    if (transferCount == 0) return;
    slotValueAddress = bidderEntry->slotValues[bidderEntry->selectedSlotIndex];
    if (*slotValueAddress == 0) return;
    *slotValueAddress = *slotValueAddress - 1;
    bidderEntry->selectedSlotIndex = 4;
    bidderEntry->settledCount = bidderEntry->settledCount + transferCount;
}

// linker-alias: gAuctionBidderSlotTransferCountsUnreferencedStorage gAuctionBidderSlotTransferCounts 6 .rodata
const s8 gAuctionBidderSlotTransferCounts[8] = { 1, 2, 3, 5, 0, 0, 0, 0 };

extern char gAuctionTipTextureFileName[];
extern const char gAuctionTip2TextureFileName[];
extern const char gAuctionMainSbnFileName[];
extern const char gAuctionPointSignTextureFileName[];
extern const char gAuctionFigureTextureFileName[];
extern const char gAuctionBetTimingGaugeBarTextureFileName[];
extern const char gAuctionNextPointIndicationTextureFileName[];
extern const char gAuctionNextPointIndication2TextureFileName[];
extern const char gAuctionChipTextureNameStorage[];
extern const char gAuctionChip2TextureNameStorage[];
extern const char gAuctionPointSignTextureNameStorage[];
extern const char gAuctionFigureTextureNameStorage[];
extern const char gAuctionBarTextureNameStorage[];
extern const char gAuctionFukiTextureNameStorage[];
extern const char gAuctionFukiFlipTextureNameStorage[];

// linker-alias: gAuctionTip2TextureFileName gAuctionTipTextureFileName 0xc .data
// linker-alias: gAuctionMainSbnFileName gAuctionTipTextureFileName 0x1c .data
// linker-alias: gAuctionPointSignTextureFileName gAuctionTipTextureFileName 0x2c .data
// linker-alias: gAuctionFigureTextureFileName gAuctionTipTextureFileName 0x40 .data
// linker-alias: gAuctionBetTimingGaugeBarTextureFileName gAuctionTipTextureFileName 0x50 .data
// linker-alias: gAuctionNextPointIndicationTextureFileName gAuctionTipTextureFileName 0x6c .data
// linker-alias: gAuctionNextPointIndication2TextureFileName gAuctionTipTextureFileName 0x8c .data
char gAuctionTipTextureFileName[172] =
    "Auc_Tip.tex\0"
    "Auc_Tip_2.tex\0\0\0"
    "AuctionMain.sbn\0"
    "Auc_pointsign.tex\0\0\0"
    "Auc_figure.tex\0\0"
    "Auc_bet_timingGauge_bar.tex\0"
    "Auc_nextpoint_indication.tex\0\0\0\0"
    "Auc_nextpoint_indication_2.tex";

const char *gAuctionResourceFileNames[8] = {
    gAuctionTipTextureFileName,
    gAuctionTip2TextureFileName,
    gAuctionMainSbnFileName,
    gAuctionPointSignTextureFileName,
    gAuctionFigureTextureFileName,
    gAuctionBetTimingGaugeBarTextureFileName,
    gAuctionNextPointIndicationTextureFileName,
    gAuctionNextPointIndication2TextureFileName,
};

const char *gAuctionTextureNames[7] = {
    gAuctionChipTextureNameStorage,
    gAuctionChip2TextureNameStorage,
    gAuctionPointSignTextureNameStorage,
    gAuctionFigureTextureNameStorage,
    gAuctionBarTextureNameStorage,
    gAuctionFukiTextureNameStorage,
    gAuctionFukiFlipTextureNameStorage,
};

// linker-alias: gAuctionSharedResourcePathFmt gAuctionLocalizedResourcePathFmt 0x10 .data
// linker-alias: gAuctionChipTextureNameStorage gAuctionLocalizedResourcePathFmt 0x1c .data
// linker-alias: gAuctionChip2TextureNameStorage gAuctionLocalizedResourcePathFmt 0x28 .data
// linker-alias: gAuctionPointSignTextureNameStorage gAuctionLocalizedResourcePathFmt 0x34 .data
// linker-alias: gAuctionFigureTextureNameStorage gAuctionLocalizedResourcePathFmt 0x44 .data
// linker-alias: gAuctionBarTextureNameStorage gAuctionLocalizedResourcePathFmt 0x50 .data
// linker-alias: gAuctionFukiTextureNameStorage gAuctionLocalizedResourcePathFmt 0x58 .data
// linker-alias: gAuctionFukiFlipTextureNameStorage gAuctionLocalizedResourcePathFmt 0x64 .data
// linker-alias: gAuctionWinSys1TextureNameStorage gAuctionLocalizedResourcePathFmt 0x74 .data
// linker-alias: gAuctionWinSys3TextureNameStorage gAuctionLocalizedResourcePathFmt 0x80 .data
// linker-alias: gAuctionWinSys2TextureNameStorage gAuctionLocalizedResourcePathFmt 0x8c .data
// linker-alias: gAuctionWinMiskTextureNameStorage gAuctionLocalizedResourcePathFmt 0x98 .data
// linker-alias: gAuctionWinTitleTextureNameStorage gAuctionLocalizedResourcePathFmt 0xa4 .data
// linker-alias: gAuctionComSignalTextureNameStorage gAuctionLocalizedResourcePathFmt 0xb0 .data
// linker-alias: gAuctionComFigureTextureNameStorage gAuctionLocalizedResourcePathFmt 0xbc .data
// linker-alias: gAuctionFoundationTextureNameStorage gAuctionLocalizedResourcePathFmt 0xc8 .data
// linker-alias: gAuctionMiniWorldBackTextureName gAuctionLocalizedResourcePathFmt 0xd8 .data
// linker-alias: gAuctionMiniWorldGraTextureNameStorage gAuctionLocalizedResourcePathFmt 0xe8 .data
// linker-alias: gAuctionFoundation4BitTextureName gAuctionLocalizedResourcePathFmt 0xf8 .data
// linker-alias: gAuctionIconTextureNameStorage gAuctionLocalizedResourcePathFmt 0x10c .data
// linker-alias: gAuctionLayoutName gAuctionLocalizedResourcePathFmt 0x118 .data
// linker-alias: gAuctionMiniMapLayoutNameStorage gAuctionLocalizedResourcePathFmt 0x124 .data
// linker-alias: gAuctionSysResourceName gAuctionLocalizedResourcePathFmt 0x130 .data
// linker-alias: gAuctionHelpLayoutNameStorage gAuctionLocalizedResourcePathFmt 0x138 .data
// linker-alias: gAuctionSsNotRulePalettePath gAuctionLocalizedResourcePathFmt 0x140 .data
// linker-alias: gAuctionSsNotRuleSelPalettePath gAuctionLocalizedResourcePathFmt 0x158 .data
// linker-alias: gAuctionSsRulePalettePath gAuctionLocalizedResourcePathFmt 0x174 .data
// linker-alias: gAuctionSsRuleSelPalettePath gAuctionLocalizedResourcePathFmt 0x188 .data
// linker-alias: gAuctionGaugePalettePath gAuctionLocalizedResourcePathFmt 0x1a0 .data
// linker-alias: gAuctionScriptEntryEmptyArgFormatStorage gAuctionLocalizedResourcePathFmt 0x1b8 .data
char gAuctionLocalizedResourcePathFmt[448] =
    "auction/%s/%s\0\0\0"
    "auction/%s\0\0"
    "chip_tex\0\0\0\0"
    "chip2_tex\0\0\0"
    "pointsign_tex\0\0\0"
    "figure_tex\0\0"
    "bar_tex\0"
    "fuki_tex\0\0\0\0"
    "fuki_flip_tex\0\0\0"
    "win_sys_1\0\0\0"
    "win_sys_3\0\0\0"
    "win_sys_2\0\0\0"
    "win_misk\0\0\0\0"
    "win_title\0\0\0"
    "com_signal\0\0"
    "com_figure\0\0"
    "auc_foundation\0\0"
    "mini_world_back\0"
    "mini_world_gra\0\0"
    "auc_foundation_4bit\0"
    "auc_icon\0\0\0\0"
    "auc_auction\0"
    "mini_map\0\0\0\0"
    "auc_sys\0"
    "help\0\0\0\0"
    "auction/ss_not_rule.plt\0"
    "auction/ss_not_rule_sel.plt\0"
    "auction/ss_rule.plt\0"
    "auction/ss_rule_sel.plt\0"
    "auction/gauge_pal.plt\0\0\0"
    "";
