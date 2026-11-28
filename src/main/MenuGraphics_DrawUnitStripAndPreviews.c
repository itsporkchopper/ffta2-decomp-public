#include "types.h"
typedef struct { s32 unit; s16 drawX; s16 drawY; u8 pad8[4]; s16 xStep; u8 padE[2]; u8 statusIconAnimationPrefix[0x10]; s32 f20; u8 statusIconCount; u8 selectedStatusFlag; s8 statusIconYOffset; u8 pad27[5]; u8 affineIndex; u8 alternateSpriteVariant : 1; u8 f2d_r : 7; u8 pad2e[2]; } MenuGraphicsUnitStripEntryView;
typedef struct { s16 textX; s16 textY; u32 f4; u32 text; u32 fc; u32 fontPaletteEntryIndex; u32 f14; u32 subBgIndex; u16 messageId; u16 pad1e; u32 cachedGraphicsBuffer; u32 f24; } MenuGraphicsUnitStripTileTextParameters;
typedef struct { u32 a, spriteEntriesAddress; } MenuGraphicsUnitSpriteGroupView;
typedef struct { u8 alternateMarkerSprites : 1; u8 b1 : 7; } MenuGraphicsStripMarkerFlagsView;
typedef struct { u8 markerEntryCount; u8 markerY; s8 markerYStep; u8 markerTargetY; MenuGraphicsStripMarkerFlagsView markerFlagsPrefix[1]; } MenuGraphicsUnitStripMarkerStatePrefix;
typedef struct { u32 formatType, b; u8 *operand; u32 fieldWidth, g, h; } MenuGraphicsEncodedValueFormatView;
typedef struct { u8 pad[0xc]; u8 *spriteGroups; } MenuGraphicsSharedSpriteGroupResourcePrefixView;
typedef struct { s32 noStripSpriteGroups; u8 propertyIconCounts[4]; s32 formattedOrderValue; MenuGraphicsEncodedValueFormatView valueFormat; u8 formattedValueText[0x40]; MenuGraphicsUnitStripTileTextParameters detailTextParameters; MenuGraphicsUnitStripTileTextParameters statusTextParameters; s32 cachedOrderUnits[20]; } MenuGraphicsUnitStripDrawWorkspace;
typedef struct { u32 f0; u32 f4; u32 f8; } E12x;
typedef struct { u8 pad[0x38c]; u32 renderedTextBytes; u32 renderedTextBuffer; } MenuGraphicsTileTextObjectPrefix;
typedef struct { s32 previewState; s32 previewUnit; s32 previewSpriteYFx12; u8 pad[0x10]; s32 imageTransferByteOffset; s32 previewOverlayYFx12; u32 pad24[1]; } MenuGraphicsUnitPreviewStateView;
typedef struct {
    MenuGraphicsUnitStripEntryView stripEntries[9]; s32 stripState; s32 stripScrollMode; u32 pad1b8; u32 pad1bc; u32 pad1c0; s32 secondaryScaleStepFx12;
    u8 pad1c8[0x6c0 - 0x1c8];
    u8 selectedOrderPosition; u8 pad6c1[0xb]; s32 statusTextObjectId; s32 detailTextObjectId; u8 cachedStatusFlag; u8 pad6d5; u8 stripDisplayMode; u8 pad6d7[0x76e - 0x6d7]; u8 previewCount; u8 pad76f[0x864 - 0x76f];
    u32 b0 : 1; u32 statusDisplayEnabled : 1; u32 unitDetailsEnabled : 1; u32 b3 : 1; u32 stripScrollingEnabled : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 unitPreviewPresentationActive : 1; u32 stripSpriteGroupsAbsent : 1; u32 b10 : 1; u32 b11 : 1;
} MenuGraphicsUnitStripRenderStateView;
extern MenuGraphicsUnitStripRenderStateView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern MenuGraphicsSharedSpriteGroupResourcePrefixView gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern u8 gMenuGraphicsStatusTextObjectId[];
extern MenuGraphicsUnitStripMarkerStatePrefix gMenuGraphicsUnitStripMarkerState;
extern u8 gMenuGraphicsUnitPropertyIconStates[];
extern s16 gMenuGraphicsUnitStripPropertyIconLayout[];
extern struct { u8 pad[0xc2]; u16 cachedDetailMessageId; } gMenuGraphicsQueuedUnitStripShiftRequests20To23TailStorage;
extern u8 gMenuGraphicsUnitStripFormattedValueTextBuffer[];
extern u8 gMenuGraphicsUnitStripSecondaryScaleState[];
extern MenuGraphicsUnitPreviewStateView gMenuGraphicsFirstUnitPreviewState[];
extern MenuGraphicsUnitSpriteGroupView *MenuGraphics_FindUnitSpriteGroup(void *);
extern u32 ClanPub_HasValueInOtherEntries(u32);
extern s32 MenuGraphics_IsUnitStripEntryFlagSet(u32);
extern void MenuGraphics_DrawSubSpritesWithFixedPointYScale(void *, s32, s32, s32);
extern void MenuGraphics_DrawSubSpritesWithFloatYScale(void *, s32, s32, s32);
extern void MenuGraphics_DrawSubSpriteGroup(u8 *, s32, s32, s32, u8, s8);
extern s32 UnitActor_StepStatusIconAnimation(void *);
extern s32 UnitActor_GetStatusIconIndex(u32, u32);
extern u8 UnitActor_GetStatusIconPaletteIndex(u32);
extern u32 UnitActor_GetSelectedStatusIconOrdinal(void *);
extern void Obj_DestroyById(void *);
extern s32 FX_ModS32(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern s32 Msg_GetString(u32, void *, void *);
extern s32 Msg_MeasureMaxLineWidth(u32, u32);
extern s32 Text_GetLineWidth(void *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Obj_CreateTileText(void *);
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void Battle_CopyCachedUnitOrder(void *, u32, u32);
extern void Text_FormatEncodedValue(void *, void *);
extern void Text_Concat(void *, s32, void *);
extern void MenuGraphics_ResetStatusTextCache(u32);
extern void Math_SubtractAndClampMinimum(void *, s32, s32);
extern void MenuGraphics_StoreBufferCopyById(u32, u32, u32);
extern void *Obj_FindById(s32);
typedef struct { u16 cacheId; u16 p; u32 bufferByteCount; E12x *buffer; } MenuGraphicsBufferCopyCacheEntryView;
extern MenuGraphicsBufferCopyCacheEntryView *MenuGraphics_FindCachedBufferCopyById(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#define STRIP_MARKER_X(idx) ((s16)((((idx) << 3) + 0x7c) - ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 1) << 3)))
#define SHARED_SUB_OBJ_SPRITE_GROUPS (gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups)
void MenuGraphics_DrawUnitStripAndPreviews(void)
{
    MenuGraphicsUnitStripRenderStateView *unitStripState;
    MenuGraphicsUnitSpriteGroupView *unitSpriteGroup;
    s32 hasMoreMarkerEntries;
    MenuGraphicsUnitStripDrawWorkspace drawWorkspace;
    u32 r4;
    s32 drawEntryIndex;
    u32 r6;
    u32 centerUnit;
    MenuGraphicsUnitStripEntryView *stripEntry;
    u32 r9;
    s32 decimalQuotient;
    s32 unitFlagTestPassed;
    u8 *propertyIconGroupCounts;
    s32 *cachedUnitOrder;
    u32 wrappedMarkerIndex;
    s32 markerIndex;
    u8 *markerSpriteData;
    MenuGraphicsUnitStripMarkerStatePrefix *stripMarkerState;
    u8 *indicatorSpriteGroup;
    s32 cc;
    s32 previewByteOffset;
    unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
    drawWorkspace.noStripSpriteGroups = 1;
    centerUnit = unitStripState->stripEntries[4].unit;
    drawEntryIndex = 0;
    goto cond;
body:
    stripEntry = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[drawEntryIndex];
    unitSpriteGroup = MenuGraphics_FindUnitSpriteGroup(stripEntry);
    if (unitSpriteGroup == 0) goto next;
    ((volatile MenuGraphicsUnitStripDrawWorkspace *)&drawWorkspace)->noStripSpriteGroups = 0;
    unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
    if (((volatile MenuGraphicsUnitStripRenderStateView *)unitStripState)->stripDisplayMode == 0) {
        if (unitStripState->selectedOrderPosition + drawEntryIndex - 5 >= 0x14) goto after;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusDisplayEnabled != 0) {
        r6 = UnitActor_StepStatusIconAnimation(stripEntry->statusIconAnimationPrefix);
        r4 = UnitActor_GetStatusIconIndex(stripEntry->selectedStatusFlag, stripEntry->unit);
        if (drawEntryIndex == 4) {
            if (stripEntry->statusIconCount == 0) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
                goto L7398;
            }
            if ((stripEntry->statusIconCount == 1 || r6 != 0) && r4 != -1) {
                r9 = (s8)(drawEntryIndex + 8);
                if (stripEntry->statusIconCount == 1) r9 = -1;
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0xf) << 3), 0x14, 0x68, r9, 2, UnitActor_GetStatusIconPaletteIndex(r4));
            }
            r9 = UnitActor_GetSelectedStatusIconOrdinal(stripEntry->statusIconAnimationPrefix);
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0x3c) << 3), 0x18, 0x61, -1, 2, 3);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0x3c) << 3), 0x13, 0x61, -1, 2, 3);
            r9 = stripEntry->statusIconCount;
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0x3c) << 3), 0x26, 0x61, -1, 2, 3);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0x3c) << 3), 0x21, 0x61, -1, 2, 3);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x230, 0x80, 0x5f, -1, 2, -1);
            if (stripEntry->statusIconCount == 1 || r6 != 0) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.cachedStatusFlag == stripEntry->selectedStatusFlag && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId != -1) goto L7398;
                r4 = (u16)(stripEntry->selectedStatusFlag + 0x2ee0);
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
                MI_CpuFill8(&drawWorkspace.statusTextParameters, 0, 0x28);
                drawWorkspace.statusTextParameters.subBgIndex = 1;
                drawWorkspace.statusTextParameters.fontPaletteEntryIndex = 0;
                drawWorkspace.statusTextParameters.textX = 0x28;
                drawWorkspace.statusTextParameters.textY = 0x68;
                Msg_GetString(r4, &drawWorkspace.statusTextParameters.text, &drawWorkspace.statusTextParameters.f14);
                drawWorkspace.statusTextParameters.messageId = r4;
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId = Obj_CreateTileText(&drawWorkspace.statusTextParameters);
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.cachedStatusFlag = stripEntry->selectedStatusFlag;
            } else if (stripEntry->statusIconCount != 1) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
            }
        } else {
            if (r6 != 0 && r4 != -1) {
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0xf) << 3), (s16)(stripEntry->drawX - 8), (s16)(stripEntry->statusIconYOffset + 0x86), (s8)(drawEntryIndex + 8), 1, UnitActor_GetStatusIconPaletteIndex(r4));
            }
        }
    }
L7398:
    if (drawEntryIndex == 4 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitDetailsEnabled != 0) {
        r6 = (u16)Unit_GetProperty(centerUnit, 0xc);
        r4 = 0;
        unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
        if (unitFlagTestPassed != 0) {
            unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
            if (unitFlagTestPassed != 0) r4 = 1;
        }
        if (r4 != 0) {
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x240, 0x80, 0x5f, -1, 2, -1);
        } else {
            r9 = Unit_GetProperty(centerUnit, 0xe);
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0x3c) << 3), 0x9a, 0x61, -1, 2, -1);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + ((r4 + 0x3c) << 3), 0x95, 0x61, -1, 2, -1);
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[4].alternateSpriteVariant == 1) {
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x250, 0x80, 0x5f, -1, 2, -1);
            } else {
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x1d8, 0x80, 0x5f, -1, 2, -1);
            }
        }
        if (r6 == gMenuGraphicsQueuedUnitStripShiftRequests20To23TailStorage.cachedDetailMessageId) {
            r4 = 0;
            unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
            if (unitFlagTestPassed != 0) {
                unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
                if (unitFlagTestPassed != 0) r4 = 1;
            }
            if (r4 == 0) goto L7754;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b11 != 1) goto L7754;
        }
        MenuGraphics_ResetStatusTextCache(r6);
        MI_CpuFill8(&drawWorkspace.detailTextParameters, 0, 0x28);
        drawWorkspace.detailTextParameters.subBgIndex = 1;
        drawWorkspace.detailTextParameters.textY = 0x68;
        r4 = 0;
        drawWorkspace.detailTextParameters.fontPaletteEntryIndex = r4;
        r4 = 0;
        unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
        if (unitFlagTestPassed != 0) {
            unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
            if (unitFlagTestPassed != 0) r4 = 1;
        }
        if (r4 != 0) {
            drawWorkspace.formattedOrderValue = Unit_GetBattleSlotProperty(centerUnit, 0x31);
            r4 = 0;
            Battle_CopyCachedUnitOrder(drawWorkspace.cachedOrderUnits, r4, 0x14);
            cachedUnitOrder = drawWorkspace.cachedOrderUnits;
            r6 = r4;
            goto c7654;
        b7644:
            { s32 cachedOrderUnit = cachedUnitOrder[r6]; if (cachedOrderUnit == centerUnit) r4++; }
            r6++;
        c7654:
            unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
            if ((s32)r6 < (s32)unitStripState->selectedOrderPosition) goto b7644;
            drawWorkspace.formattedOrderValue = drawWorkspace.formattedOrderValue + r4;
            MI_CpuFill8(&drawWorkspace.valueFormat, 0, 0x18);
            drawWorkspace.valueFormat.formatType = 2;
            drawWorkspace.valueFormat.operand = (u8 *)&drawWorkspace.formattedOrderValue;
            Text_FormatEncodedValue(drawWorkspace.formattedValueText, &drawWorkspace.valueFormat);
            r9 = Msg_GetString(0x237b, 0, 0);
            Text_Concat(gMenuGraphicsUnitStripFormattedValueTextBuffer, r9, drawWorkspace.formattedValueText);
            drawWorkspace.detailTextParameters.text = (u32)gMenuGraphicsUnitStripFormattedValueTextBuffer;
            drawWorkspace.detailTextParameters.textX = 0xb8 - (Text_GetLineWidth(gMenuGraphicsUnitStripFormattedValueTextBuffer, 0) >> 1);
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.detailTextObjectId = Obj_CreateTileText(&drawWorkspace.detailTextParameters);
        } else {
            drawWorkspace.detailTextParameters.messageId = r6;
            Msg_GetString(r6, &drawWorkspace.detailTextParameters.text, &drawWorkspace.detailTextParameters.f14);
            drawWorkspace.detailTextParameters.textX = 0xb8 - (Msg_MeasureMaxLineWidth(r6, 0) >> 1);
            {
                MenuGraphicsBufferCopyCacheEntryView *cachedTextBufferEntry = MenuGraphics_FindCachedBufferCopyById(drawWorkspace.detailTextParameters.messageId);
                if (cachedTextBufferEntry != 0) drawWorkspace.detailTextParameters.cachedGraphicsBuffer = (u32)cachedTextBufferEntry->buffer;
                cc = Obj_CreateTileText(&drawWorkspace.detailTextParameters);
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.detailTextObjectId = cc;
                if (cachedTextBufferEntry == 0) {
                    MenuGraphicsTileTextObjectPrefix *textObject = Obj_FindById(cc);
                    MenuGraphics_StoreBufferCopyById(drawWorkspace.detailTextParameters.messageId, textObject->renderedTextBytes, textObject->renderedTextBuffer);
                }
            }
        }
    }
L7754:
    if (drawEntryIndex == 4 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusDisplayEnabled != 0) {
        propertyIconGroupCounts = drawWorkspace.propertyIconCounts;
        propertyIconGroupCounts[0] = 0;
        propertyIconGroupCounts[1] = 0;
        propertyIconGroupCounts[2] = 0;
        propertyIconGroupCounts[3] = 0;
        r6 = 1;
        goto c78c4;
    b77a0:
        indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + ((r6 + 0x26) << 3);
        switch (gMenuGraphicsUnitPropertyIconStates[r6]) {
        case 0:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[0] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[0]), gMenuGraphicsUnitStripPropertyIconLayout[1], -1, 2, -1);
            drawWorkspace.propertyIconCounts[0]++;
            break;
        case 2:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[4] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[1]), gMenuGraphicsUnitStripPropertyIconLayout[5], -1, 2, -1);
            drawWorkspace.propertyIconCounts[1]++;
            break;
        case 3:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[2] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[2]), gMenuGraphicsUnitStripPropertyIconLayout[3], -1, 2, -1);
            drawWorkspace.propertyIconCounts[2]++;
            break;
        case 4:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[6] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[3]), gMenuGraphicsUnitStripPropertyIconLayout[7], -1, 2, -1);
            drawWorkspace.propertyIconCounts[3]++;
            break;
        default:
            break;
        }
        r6++;
    c78c4:
        if ((s32)r6 < 9) goto b77a0;
        if (drawWorkspace.propertyIconCounts[0] != 0 || drawWorkspace.propertyIconCounts[1] != 0 || drawWorkspace.propertyIconCounts[2] != 0 || drawWorkspace.propertyIconCounts[3] != 0) {
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x1d0, 0x80, 0x60, -1, 2, -1);
        }
    }
    if (stripEntry->drawY >= 0xe6) goto next;
    if (drawEntryIndex == 4 && stripEntry->xStep == 0) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 5; else stripEntry->affineIndex = 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x258, stripEntry->drawX, stripEntry->drawY, 5);
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 5);
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 5);
        }
        MenuGraphics_DrawSubSpritesWithFixedPointYScale(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, stripEntry->affineIndex);
        goto next;
    }
    if ((drawEntryIndex == 3 && stripEntry->xStep < 0) || (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripState == 2 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripScrollMode == 0 && drawEntryIndex == 0)) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 6; else stripEntry->affineIndex = 2;
        Math_SubtractAndClampMinimum(gMenuGraphicsUnitStripSecondaryScaleState, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12, 0x1000);
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x258, stripEntry->drawX, stripEntry->drawY, 6);
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 6);
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 6);
        }
        MenuGraphics_DrawSubSpritesWithFloatYScale(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, stripEntry->affineIndex);
        goto next;
    }
    if (drawEntryIndex == 5 && stripEntry->xStep > 0) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 6; else stripEntry->affineIndex = 2;
        Math_SubtractAndClampMinimum(gMenuGraphicsUnitStripSecondaryScaleState, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondaryScaleStepFx12, 0x1000);
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x258, stripEntry->drawX, stripEntry->drawY, 6);
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 6);
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 6);
        }
        MenuGraphics_DrawSubSpritesWithFloatYScale(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, stripEntry->affineIndex);
        goto next;
    }
    if (stripEntry->affineIndex != 3 && stripEntry->affineIndex != 7) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 4; else stripEntry->affineIndex = 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 2) {
        if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x258, stripEntry->drawX, stripEntry->drawY, 4, 1, -1);
        if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 4, 1, -1);
    } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 1) {
        if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->unit) != 0) MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x260, stripEntry->drawX, stripEntry->drawY, 4, 1, -1);
    }
    MenuGraphics_DrawSubSpriteGroup((u8 *)unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, (s8)stripEntry->affineIndex, 1, -1);
next:
    drawEntryIndex++;
cond:
    if (drawEntryIndex < 9) goto body;
after:
    if (drawWorkspace.noStripSpriteGroups != 0) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSpriteGroupsAbsent = 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.statusTextObjectId != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
        MenuGraphics_ResetStatusTextCache(0);
    } else {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSpriteGroupsAbsent = 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSpriteGroupsAbsent == 0) {
        stripMarkerState = &gMenuGraphicsUnitStripMarkerState;
        stripMarkerState->markerY += stripMarkerState->markerYStep;
        if (stripMarkerState->markerY == stripMarkerState->markerTargetY) stripMarkerState->markerYStep = 0;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
            markerSpriteData = SHARED_SUB_OBJ_SPRITE_GROUPS;
            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x188, STRIP_MARKER_X((s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 1)), stripMarkerState->markerY, -1, 3, -1);
            if (stripMarkerState->markerEntryCount > 1) {
                hasMoreMarkerEntries = 1;
                drawEntryIndex = 0;
                goto c7f34;
            b7e5c:
                if (stripMarkerState->markerEntryCount - 1 <= drawEntryIndex) {
                    hasMoreMarkerEntries = 0;
                    goto L7f3c;
                }
                markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 2 - drawEntryIndex);
                if (markerIndex < 0) {
                    markerIndex = (s16)(markerIndex + stripMarkerState->markerEntryCount);
                    if (stripMarkerState->markerEntryCount <= 8) {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                    } else {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                    }
                } else {
                    MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                }
                drawEntryIndex++;
            c7f34:
                if (drawEntryIndex < 3) goto b7e5c;
            L7f3c:
                if (hasMoreMarkerEntries != 0) {
                    drawEntryIndex = 0;
                    goto c8068;
                b7f8c:
                    if (stripMarkerState->markerEntryCount - 1 <= drawEntryIndex + 3) {
                        hasMoreMarkerEntries = 0;
                        goto L8070;
                    }
                    markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + drawEntryIndex);
                    if (stripMarkerState->markerEntryCount <= markerIndex) {
                        markerIndex = (s16)(markerIndex - stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    } else {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                    }
                    drawEntryIndex++;
                c8068:
                    if (drawEntryIndex < 3) goto b7f8c;
                }
            L8070:
                if (hasMoreMarkerEntries != 0) {
                    u8 *edgeMarkerSpriteData;
                    edgeMarkerSpriteData = SHARED_SUB_OBJ_SPRITE_GROUPS;
                    markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition - 5);
                    if (markerIndex < 0) {
                        wrappedMarkerIndex = (s16)(markerIndex + stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    } else {
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(edgeMarkerSpriteData + 0x1a8, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    }
                    edgeMarkerSpriteData = SHARED_SUB_OBJ_SPRITE_GROUPS;
                    markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + 3);
                    if (stripMarkerState->markerEntryCount <= markerIndex) {
                        wrappedMarkerIndex = (s16)(markerIndex - stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    } else {
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(edgeMarkerSpriteData + 0x198, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    }
                    if (stripMarkerState->markerEntryCount > 8) {
                        drawEntryIndex = 0;
                        goto c835c;
                    b82cc:
                        markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition + 4 + drawEntryIndex);
                        if (stripMarkerState->markerEntryCount <= markerIndex) markerIndex = (s16)(markerIndex - stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                        drawEntryIndex++;
                    c835c:
                        if (drawEntryIndex < stripMarkerState->markerEntryCount - 9) goto b82cc;
                    }
                }
            }
        } else {
            drawEntryIndex = 0;
            goto c845c;
        b838c:
            {
                u32 markerVariantOffset = 0;
                if (stripMarkerState->markerFlagsPrefix[drawEntryIndex].alternateMarkerSprites == 1) markerVariantOffset = 4;
                cc = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition;
                if (drawEntryIndex == cc - 5) {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + ((markerVariantOffset + 0x35) << 3);
                } else if (drawEntryIndex == cc - 1) {
                    if (markerVariantOffset == 0) indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + 0x188; else indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + 0x248;
                } else if (drawEntryIndex >= cc - 4 && drawEntryIndex <= cc + 2) {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + ((markerVariantOffset + 0x32) << 3);
                } else if (drawEntryIndex == cc + 3) {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + ((markerVariantOffset + 0x33) << 3);
                } else {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + ((markerVariantOffset + 0x34) << 3);
                }
            }
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, STRIP_MARKER_X(drawEntryIndex), stripMarkerState->markerY, -1, 3, -1);
            drawEntryIndex++;
        c845c:
            if (drawEntryIndex < stripMarkerState->markerEntryCount) goto b838c;
        }
    }
    drawEntryIndex = 0;
    cc = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewCount;
    goto c84dc;
b8480:
    previewByteOffset = drawEntryIndex * 0x28;
    if (*(s32 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset) >= 2 && *(s32 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset) <= 4) {
        MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x68, (s16)(previewByteOffset + 0x1c), (((MenuGraphicsUnitPreviewStateView *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->previewSpriteYFx12 << 4) >> 16, 0, 0, -1);
        goto L84e4;
    }
    drawEntryIndex++;
c84dc:
    if (drawEntryIndex < cc) goto b8480;
L84e4:
    drawEntryIndex = 0;
    goto c854c;
b8504:
    previewByteOffset = drawEntryIndex * 0x28;
    if (*(s32 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset) == 6) {
        MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x238, (s16)(previewByteOffset + 0x1c), (((MenuGraphicsUnitPreviewStateView *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->previewOverlayYFx12 << 4) >> 16, -1, 2, -1);
    }
    drawEntryIndex++;
c854c:
    if (drawEntryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewCount) goto b8504;
}
