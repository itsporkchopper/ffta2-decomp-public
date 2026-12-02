#include "menu_graphics_scene_task.h"
#include "types.h"
#include "menu_graphics_resource.h"
#include "pad.h"
#include "item_info_stat_tilemap_storage.h"

typedef struct { u16 abilityId; u16 entryIndex; u8 costOrItemCount; u8 rowFlags; u8 e[2]; } AbilityListRowAccess;

/* One row from ItemAbility_BuildLearningRows (12 bytes). */

typedef struct {
    u8 pageIndex;                          /* 0x00 */
    u8 pageCount;
    u16 abilityRowCount;
    u16 itemId;                            /* 0x04 */
    u8 pad06[6];
    u8 *sharedGraphicsData;                /* 0x0c */
    u32 *abilityProgressPointers;          /* 0x10 */
    u32 unit;                              /* 0x14 */
    u32 *abilityProgressLimits;            /* 0x18 */
    s32 abilityGroupSelector;              /* 0x1c */
    u32 f20;                               /* 0x20 */
    AbilityListRowAccess *abilityRows;     /* 0x24 */
    u8 pad28[4];
    u32 shutdownRequested;                 /* 0x2c */
    u32 f30;
    u32 detailRedrawRequested;             /* 0x34 */
    u32 fullRefreshRequested;              /* 0x38 */
    u32 ready;                             /* 0x3c */
    u8 pad40[0x94 - 0x40];                 /* gItemInfoStatTilemapPointers */
    u16 firstLabelMessageId;               /* 0x94 */
    u16 secondLabelMessageId;
    s8 firstDetailOamIndex;                /* 0x98 */
} ItemInfoState;

typedef struct {
    s32 detailView;                        /* 0x00 */
    u32 nextDetailView;
    u32 transitionState;                   /* 0x08 */
    s16 panelX;                            /* 0x0c */
    s16 panelY;
    s16 scrollTarget;                      /* 0x10 */
    s16 scrollStep;
    u8 pad14[0x50 - 0x14];
} ItemInfoDetailPanel;

extern ItemInfoState gItemInfoState;
extern ItemInfoDetailPanel gItemInfoDetailPanel;
extern MenuGraphicsSpriteResource gItemInfoSpriteLoad;
extern MenuGraphicsPaletteResource gItemInfoBgPaletteLoad;
extern MenuGraphicsCharacterResource gItemInfoBgCharacterLoad;
/* BG2 setup stores are relative to the beginning of the BG0/BG2 pair. */
extern MenuGraphicsTilemapResource gItemInfoBg0TilemapLoad[2];
extern MenuGraphicsTilemapResource gItemInfoBg2TilemapLoad;
extern MenuGraphicsCharacterResource gItemInfoSharedCharacterLoad;
extern MenuGraphicsPaletteResource gItemInfoSharedObjPaletteLoad;
extern s16 gItemInfoViewLayoutPrefix[];
extern s32 gItemInfoDetailTextHandles[];
extern u8 gItemInfoAbilityProgressBarTemplate[];
extern MenuGraphicsTilemapResource gItemInfoFirstStatTilemapLoadPrefix[20];
/* Keep the interior label bases used by the stat tilemap loops. */
extern u8 gItemInfoFirstStatTilemapScreenOffset[];
extern u8 gItemInfoStatTilemapLoadArrayTail[];
extern u8 gItemInfoFirstStatTilemapLoadPayload[];
extern u32 gItemInfoStatComparison;

extern void *Mem_AllocByCategory(u32 allocationByteCount, u32 allocationCategory);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern s32 TransferQueue_PushAndFree(u32 transferKind, u32 destination, u32 sourceAddress, u32 byteCount);
extern s32 TransferQueue_Push(u32 transferKind, u32 destination, u32 sourceAddress, u32 byteCount);
extern s32 JobLabel_GetAtlasIndex(u32 jobLabelId);
extern void Obj_DestroyById(void *objectIdInOut);
extern void ItemInfo_ClearItemIcon(u32 idx, u32 bgIndex);
extern void Bg_SetSubScroll(u32 bgIndex, s32 scrollX, u32 scrollY);
extern void Bg_ConfigureSubLayout(u32 mode);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *resource, u32 resourceIndex, u32 allocationCategory);
extern BOOL MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *resource);
extern BOOL MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characters);
extern BOOL MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *tilemap);
extern BOOL MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *spriteResource);
extern void MenuGraphics_UploadSubBgPalette(MenuGraphicsPaletteResource *palette);
extern void MenuGraphics_UploadSubObjPalette(MenuGraphicsPaletteResource *palette);
extern void MenuGraphics_UploadSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex);
extern void MenuGraphics_UploadSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex);
extern void MenuGraphics_UploadSubObjTextures(MenuGraphicsSpriteResource *spriteResource);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex, s32 clearVram);
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *palette, s32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex, s32 clearVram);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *spriteResource, s32 clearVram);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *palette, s32 clearPalette);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(void *buffer);
extern void MenuGraphics_LoadSubResourcePositions(void *yieldContext, u32 sectionIndex, void *destination);
extern void MenuGraphics_DrawSubSpriteRange(void *spriteList, s32 firstSpriteIndex, s32 lastSpriteIndex, s32 offsetX, s32 offsetY, s32 priority, s32 colorMode, s32 paletteOverride);
extern s32 MenuGraphics_DrawSubSprites();
extern u32 G2S_GetBG2ScrPtr(void);
extern void *ResourceHeap_Alloc(u32 heapId, u32 byteCount);
extern void ResourceHeap_Free();
extern void ItemInfo_AllocateItemIconTiles(void);
extern u64 _u32_div_f(u32 numerator, u32 denominator);
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern void ItemInfo_PreviousAbilityPage(void);
extern void ItemInfo_NextAbilityPage(void);
extern void ItemInfo_RequestDetailView(u32 detailView);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void ItemInfo_UpdateItemIcon(u32 iconSlot, u32 itemId, u32 bgIndex);
extern u32 ItemAbility_BuildLearningRows(u32 unit, u32 itemId, u32 clearRowCount, void *learningRows);
extern u32 Unit_BuildAbilityRows(u32 rowCapacity, void *outputRows, u32 unit, void *query);
extern u32 Unit_GetAbilityProgressPointer(u32 unit, u32 abilityId, u32 entryIndex, u32 unitType, void *learningLimitOutput, u32 e, u32 f);
extern void DC_FlushRange(void *p, u32 n);
extern void GXS_LoadBG2Scr(void *source, s32 destinationOffset, s32 byteCount);

#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void ItemInfo_UploadAbilityProgressBar(u32 barSlot, u32 progressValue, u32 progressLimit)
{
    s32 oddColumnFlag;
    s32 i;
    u8 *progressBuffer;
    u32 textureByteOffset;
    s32 missingColumnCount;
    u32 start;
    s32 wholeClearBytes;
    u32 wholeTilesToClear;
    u32 partialTileColumns;
    u8 *clearBuffer;
    u32 tileRowBits;

    switch (barSlot) {
    case 0: textureByteOffset = 0x2d00; break;
    case 1: textureByteOffset = 0x3100; break;
    case 2: textureByteOffset = 0x3400; break;
    case 3: textureByteOffset = 0x3780; break;
    case 4: textureByteOffset = 0x3880; break;
    case 5: textureByteOffset = 0x3980; break;
    case 6: textureByteOffset = 0x3a80; break;
    case 7: textureByteOffset = 0x3b80; break;
    default: return;
    }
    if (progressLimit == 0) {
        clearBuffer = Mem_AllocByCategory(0x100, 0);
        MI_CpuFill8(clearBuffer, 0, 0x100);
        TransferQueue_PushAndFree(0x23, (u32)gItemInfoSpriteLoad.textureOffset + textureByteOffset, (u32)clearBuffer, 0x100);
        return;
    }
    if (progressValue >= progressLimit) {
        TransferQueue_Push(0x23, (u32)gItemInfoSpriteLoad.textureOffset + textureByteOffset, (u32)gItemInfoAbilityProgressBarTemplate, 0x100);
        return;
    }
    missingColumnCount = (s32)((progressLimit - progressValue) * 0x3e) / (s32)progressLimit + 1;
    progressBuffer = Mem_AllocByCategory(0x100, 0);
    wholeTilesToClear = (u32)missingColumnCount >> 3;
    start = 7 - wholeTilesToClear;
    partialTileColumns = missingColumnCount & 7;
    if (partialTileColumns == 0) start++;
    MI_CpuCopy8(gItemInfoAbilityProgressBarTemplate, progressBuffer, 0x100);
    i = start + 1;
    goto c1;
b1:
    MI_CpuFill8(progressBuffer + i * 0x20, 0, 0x20);
    i++;
c1:
    if (i < 8) goto b1;
    if (wholeTilesToClear + start == 8) {
        MI_CpuFill8(progressBuffer + start * 0x20, 0, 0x20);
    } else {
        i = 0;
        wholeClearBytes = partialTileColumns >> 1;
        start = (u32)(progressBuffer + start * 0x20);
        goto c2;
b2:
        oddColumnFlag = missingColumnCount & 1;
        {
            tileRowBits = ((u32 *)start)[i];
            if (oddColumnFlag == 0) {
                switch (wholeClearBytes) {
                case 1: tileRowBits &= 0x00ffffff; break;
                case 2: tileRowBits &= 0xffff; break;
                case 3: tileRowBits &= 0xff; break;
                case 4: tileRowBits = 0; break;
                }
            } else {
                switch (wholeClearBytes) {
                case 0: tileRowBits &= 0x0fffffff; break;
                case 1: tileRowBits &= 0xfffff; break;
                case 2: tileRowBits &= 0xfff; break;
                case 3: tileRowBits &= 0xf; break;
                }
            }
            ((u32 *)start)[i] = tileRowBits;
            i++;
        }
c2:
        if (i < 8) goto b2;
    }
    TransferQueue_PushAndFree(0x23, (u32)gItemInfoSpriteLoad.textureOffset + textureByteOffset, (u32)progressBuffer, 0x100);
}
#pragma opt_strength_reduction reset
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
#pragma opt_common_subs reset

void ItemInfo_UploadJobLabel(u32 labelSlotIndex, u32 jobLabelId)
{
    u32 sel = labelSlotIndex;
    u8 *labelTexture;
    s32 atlasIndex;
    u8 *atlasLabel;
    labelTexture = Mem_AllocByCategory(0x200, 0);
    MI_CpuFill8(labelTexture, 0, 0x200);
    switch (sel) {
    case 0: sel = 0x2b00; break;
    case 1: sel = 0x2f00; break;
    case 2: sel = 0x3200; break;
    default: return;
    }
    atlasIndex = JobLabel_GetAtlasIndex(jobLabelId);
    atlasLabel = gItemInfoState.sharedGraphicsData + (((atlasIndex >> 2) << 6) + (((u32)atlasIndex << 30) >> 27)) * 0x20;
    MI_CpuCopy8(atlasLabel, labelTexture, 0x80);
    MI_CpuCopy8(atlasLabel + 0x400, labelTexture + 0x80, 0x80);
    MI_CpuCopy8(atlasLabel + 0x80, labelTexture + 0x100, 0x80);
    MI_CpuCopy8(atlasLabel + 0x480, labelTexture + 0x180, 0x80);
    TransferQueue_PushAndFree(0x23, (u32)gItemInfoSpriteLoad.textureOffset + sel, (u32)labelTexture, 0x200);
}

#pragma opt_strength_reduction off
void ItemInfo_InitDetailPanel(void)
{
    s32 textIndex;
    MI_CpuFill8(&gItemInfoDetailPanel, 0, 0x50);
    gItemInfoDetailPanel.panelX = 0x180;
    gItemInfoDetailPanel.panelY = 0x60;
    textIndex = 0;
    goto c;
b:
    gItemInfoDetailTextHandles[textIndex] = -1;
    ((u16 *)(gItemInfoDetailTextHandles + 10))[textIndex] = -1;
    textIndex++;
c:
    if (textIndex < 10) goto b;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void ItemInfo_ClearDetailContent(void)
{
    s32 i;
    i = 0;
    goto c;
b:
    if (gItemInfoDetailTextHandles[i] != -1) Obj_DestroyById(&gItemInfoDetailTextHandles[i]);
    gItemInfoDetailTextHandles[i] = -1;
    ((u16 *)(gItemInfoDetailTextHandles + 10))[i] = -1;
    i++;
c:
    if (i < 10) goto b;
    i = 0;
    goto c2;
b2:
    if (i == 6) ItemInfo_ClearItemIcon((u8)i, 1);
    else ItemInfo_ClearItemIcon((u8)i, 3);
    i++;
c2:
    if (i < 7) goto b2;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

void ItemInfo_ResetDetailPanel(void)
{
    ItemInfo_ClearDetailContent();
    ItemInfo_InitDetailPanel();
    Bg_SetSubScroll(3, 0, 0);
}

void ItemInfo_PrepareView(void)
{
    Bg_ConfigureSubLayout(4);
    gItemInfoState.shutdownRequested = 0;
    gItemInfoState.ready = 0;
    gItemInfoState.fullRefreshRequested = 1;
    gItemInfoState.detailRedrawRequested = 0;
    ItemInfo_InitDetailPanel();
    MenuGraphics_ResetSubDisplay();
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void ItemInfo_LoadViewGraphics(u32 viewSelector, MenuGraphicsTaskYieldContextPrefix *yieldContext)
{
    s32 statTilemapIndex;
    s32 tilemapRow;
    u32 tilemapData;
    u32 resourceByteOffset;
    MenuGraphicsTilemapResource *statTilemapLoad;

    MI_CpuFill8(&gItemInfoBgPaletteLoad, 0, sizeof(gItemInfoBgPaletteLoad));
    gItemInfoBgPaletteLoad.paletteOffset = -1;
    gItemInfoBgPaletteLoad.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoBgPaletteLoad, 0x25, 2);

    MI_CpuFill8(&gItemInfoBgCharacterLoad, 0, sizeof(gItemInfoBgCharacterLoad));
    gItemInfoBgCharacterLoad.characterOffset = -1;
    gItemInfoBgCharacterLoad.allocStagingBuffer = 1;
    MenuGraphics_BeginResourceLoad(&gItemInfoBgCharacterLoad, 0x26, 0);

    MI_CpuFill8(&gItemInfoBg0TilemapLoad[0], 0, sizeof(gItemInfoBg0TilemapLoad[0]));
    gItemInfoBg0TilemapLoad[0].screenOffset = -1;
    gItemInfoBg0TilemapLoad[0].heapId = 5;

    MI_CpuFill8(&gItemInfoBg2TilemapLoad, 0, sizeof(gItemInfoBg2TilemapLoad));
    gItemInfoBg0TilemapLoad[1].screenOffset = -1;
    gItemInfoBg0TilemapLoad[1].heapId = 5;
    switch (viewSelector) {
    case 0:
        MenuGraphics_BeginResourceLoad(&gItemInfoBg0TilemapLoad[0], 0x27, 2);
        MenuGraphics_BeginResourceLoad(&gItemInfoBg2TilemapLoad, 0x28, 2);
        break;
    case 1:
        MenuGraphics_BeginResourceLoad(&gItemInfoBg0TilemapLoad[0], 0x27, 2);
        MenuGraphics_BeginResourceLoad(&gItemInfoBg2TilemapLoad, 0x29, 2);
        break;
    }
    for (;;) {
        yieldContext->yieldToScheduler(1);
        if (MenuGraphics_FinishResourceLoad(&gItemInfoBgPaletteLoad) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&gItemInfoBgCharacterLoad) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gItemInfoBg0TilemapLoad[0]) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gItemInfoBg2TilemapLoad) == 0) continue;
        break;
    }
    MenuGraphics_UploadSubBgPalette(&gItemInfoBgPaletteLoad);
    MenuGraphics_UploadSubBgCharacters(&gItemInfoBgCharacterLoad, 0);
    MenuGraphics_UploadSubBgTilemap(&gItemInfoBg0TilemapLoad[0], 0);
    MenuGraphics_UploadSubBgTilemap(&gItemInfoBg2TilemapLoad, 2);

    MI_CpuFill8(&gItemInfoSpriteLoad, 0, sizeof(gItemInfoSpriteLoad));
    gItemInfoSpriteLoad.textureOffset = -1;
    gItemInfoSpriteLoad.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoSpriteLoad, 0x2b, 2);

    MI_CpuFill8(&gItemInfoSharedCharacterLoad, 0, sizeof(gItemInfoSharedCharacterLoad));
    gItemInfoSharedCharacterLoad.characterOffset = -1;
    gItemInfoSharedCharacterLoad.allocStagingBuffer = 1;
    MenuGraphics_BeginResourceLoad(&gItemInfoSharedCharacterLoad, 0x40, 0);

    MI_CpuFill8(&gItemInfoSharedObjPaletteLoad, 0, sizeof(gItemInfoSharedObjPaletteLoad));
    gItemInfoSharedObjPaletteLoad.paletteOffset = -1;
    gItemInfoSharedObjPaletteLoad.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoSharedObjPaletteLoad, 0x2a, 2);

    for (;;) {
        yieldContext->yieldToScheduler(1);
        if (MenuGraphics_FinishSpriteLoad(&gItemInfoSpriteLoad) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(&gItemInfoSharedObjPaletteLoad) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&gItemInfoSharedCharacterLoad) == 0) continue;
        break;
    }
    MI_CpuCopy8(gItemInfoSpriteLoad.textureData + 0x2d00, gItemInfoAbilityProgressBarTemplate, 0x100);
    MenuGraphics_UploadSubObjPalette(&gItemInfoSharedObjPaletteLoad);
    MenuGraphics_UploadSubObjTextures(&gItemInfoSpriteLoad);
    gItemInfoState.sharedGraphicsData = gItemInfoSharedCharacterLoad.characterData;
    gItemInfoSharedCharacterLoad.characterData = 0;

    if (viewSelector == 0) {
        statTilemapIndex = 0;
        goto c1;
b1:
        resourceByteOffset = statTilemapIndex * sizeof(*statTilemapLoad);
        statTilemapLoad = (MenuGraphicsTilemapResource *)((u8 *)gItemInfoFirstStatTilemapLoadPrefix + resourceByteOffset);
        MI_CpuFill8(statTilemapLoad, 0, sizeof(*statTilemapLoad));
        *(volatile u32 *)(gItemInfoFirstStatTilemapScreenOffset + resourceByteOffset) = -1;
        *(volatile u32 *)(gItemInfoStatTilemapLoadArrayTail + resourceByteOffset) = 5;
        ((volatile MenuGraphicsTilemapResource *)((u8 *)gItemInfoFirstStatTilemapLoadPrefix + resourceByteOffset))->allocByCategory = 1;
        MenuGraphics_BeginResourceLoad(statTilemapLoad, statTilemapIndex + 0x2c, 0);
        statTilemapIndex++;
c1:
        if (statTilemapIndex < 0x14) goto b1;
        do {
            yieldContext->yieldToScheduler(1);
            statTilemapIndex = 0;
            goto c2;
b2:
            if (MenuGraphics_FinishTilemapLoad(&gItemInfoFirstStatTilemapLoadPrefix[statTilemapIndex]) == 0) goto d2;
            statTilemapIndex++;
c2:
            if (statTilemapIndex < 0x14) goto b2;
d2:
            ;
        } while (statTilemapIndex != 0x14);
        statTilemapIndex = 0;
        goto c3;
b3:
        if (statTilemapIndex == 0) tilemapData = G2S_GetBG2ScrPtr();
        else tilemapData = *(u32 *)(gItemInfoFirstStatTilemapLoadPayload + (statTilemapIndex - 1) * 0x28);
        gItemInfoStatTilemapPointers[statTilemapIndex] = (u8 *)ResourceHeap_Alloc(4, 0x68);
        tilemapRow = 0;
        goto c4;
b4:
        MI_CpuCopy8((u8 *)tilemapData + ((tilemapRow + 9) * 0x20 + 0xc) * 2, gItemInfoStatTilemapPointers[statTilemapIndex] + tilemapRow * 8, 8);
        tilemapRow++;
c4:
        if (tilemapRow < 0xd) goto b4;
        if (statTilemapIndex > 0) MenuGraphics_ReleaseSubBgTilemap(&gItemInfoFirstStatTilemapLoadPrefix[statTilemapIndex - 1], 2, 0);
        statTilemapIndex++;
c3:
        if (statTilemapIndex < 0x15) goto b3;
    }
    ItemInfo_AllocateItemIconTiles();
    MenuGraphics_LoadSubResourcePositions(yieldContext, 1, gItemInfoViewLayoutPrefix);
    gItemInfoState.ready = 1;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
void ItemInfo_ReleaseViewGraphics(void)
{
    s32 i;
    u32 statTilemapData;
    ItemInfoState *state = &gItemInfoState;
    state->ready = 0;
    MenuGraphics_ReleaseSubBgPalette(&gItemInfoBgPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoBgCharacterLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoBg0TilemapLoad[0], 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoBg2TilemapLoad, 2, 0);
    MenuGraphics_ReleaseSprites(&gItemInfoSpriteLoad, 0);
    MenuGraphics_ReleaseSubObjPalette(&gItemInfoSharedObjPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoSharedCharacterLoad, 0, 0);
    MenuGraphics_ReleaseCharacterStagingBuffer(state->sharedGraphicsData);
    state->sharedGraphicsData = 0;
    i = 0;
    goto c;
b:
    statTilemapData = (u32)gItemInfoStatTilemapPointers[i];
    if (statTilemapData != 0) {
        ResourceHeap_Free(4, statTilemapData);
        gItemInfoStatTilemapPointers[i] = 0;
    }
    i++;
c:
    if (i < 0x15) goto b;
    MenuGraphics_ResetSubDisplay();
}
#pragma opt_strength_reduction reset

void MenuText_ClearCachedMessage(void *textObjectId, u16 *cachedMessageId)
{
    Obj_DestroyById(textObjectId);
    *cachedMessageId = 0xffff;
}

#pragma opt_loop_invariants off
void ItemInfo_DrawNumber(u32 signedMode, s16 value, u32 maxDigits, s32 rightX, u32 y, s32 digitSpacing, u32 showLeadingZeros, u32 glyphBankSelector, u32 paletteOverride, u32 priority, u32 useOverflowGlyphs)
{
    u32 glyphBaseIndex;
    u8 digitIndex;
    u8 powerIndex;
    u32 decimalPower;
    u32 digit;
    u64 quotient_remainder;

    if (signedMode != 0 && value == 0) return;
    if (glyphBankSelector != 0) glyphBaseIndex = 4;
    else glyphBaseIndex = 0xe;
    if (signedMode != 0 && value > 0) {
        paletteOverride = 5;
    } else if (signedMode != 0 && value < 0) {
        value *= -1;
        paletteOverride = 6;
    }
    if (value > 0x3e7) {
        if (useOverflowGlyphs != 0) {
            digitIndex = 0;
            value = 0;
            goto c1;
b1:
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x3d, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
            digitIndex = (u8)(digitIndex + 1);
c1:
            if (digitIndex < maxDigits) goto b1;
            return;
        }
        value = 0x3e7;
    }
    digitIndex = 0;
    goto c2;
b2:
    decimalPower = 10;
    powerIndex = 0;
    goto c3;
b3:
    decimalPower = decimalPower * 10;
    powerIndex = (u8)(powerIndex + 1);
c3:
    if (powerIndex < digitIndex) goto b3;
    if ((u32)value >= decimalPower / 10 || showLeadingZeros != 0 || (digitIndex == 0 && value == 0)) {
        quotient_remainder = _u32_div_f((u32)value, decimalPower);
        digit = (u32)_u32_div_f((u32)(quotient_remainder >> 32) * 10, decimalPower);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + (glyphBaseIndex + digit), (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
    } else if (signedMode != 0 && paletteOverride == 5) {
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x18, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
        return;
    } else {
        if (signedMode == 0) return;
        if (paletteOverride != 6) return;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x19, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
        return;
    }
    digitIndex = (u8)(digitIndex + 1);
c2:
    if (digitIndex < maxDigits) goto b2;
}
#pragma opt_loop_invariants reset

#pragma opt_common_subs off
#pragma opt_propagation off
void ItemInfo_UpdateDetailTransition(void)
{
    s16 scrollTarget;
    u32 detailRedrawRequestValue;
    switch (gItemInfoDetailPanel.transitionState) {
    case 0:
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel.panelX, 1);
        return;
    case 1:
        gItemInfoDetailPanel.panelX = gItemInfoDetailPanel.panelX + gItemInfoDetailPanel.scrollStep;
        gItemInfoState.detailRedrawRequested = 1;
        scrollTarget = gItemInfoDetailPanel.scrollTarget;
        if (gItemInfoDetailPanel.panelX <= scrollTarget) {
            gItemInfoDetailPanel.panelX = scrollTarget;
            gItemInfoDetailPanel.scrollStep = 0;
            gItemInfoDetailPanel.transitionState = 2;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel.panelX, 1);
        return;
    case 2:
        if (gItemInfoDetailPanel.detailView != 4) return;
        if (Pad_GetPressed() & 0x20) {
            ItemInfo_PreviousAbilityPage();
            return;
        }
        if ((Pad_GetPressed() & 0x10) == 0) return;
        ItemInfo_NextAbilityPage();
        return;
    case 3:
        gItemInfoDetailPanel.panelX = gItemInfoDetailPanel.panelX + gItemInfoDetailPanel.scrollStep;
        gItemInfoState.detailRedrawRequested = 1;
        scrollTarget = gItemInfoDetailPanel.scrollTarget;
        if (gItemInfoDetailPanel.panelX >= scrollTarget) {
            gItemInfoDetailPanel.panelX = scrollTarget;
            ItemInfo_ClearDetailContent();
            ItemInfo_InitDetailPanel();
        } else {
            if (gItemInfoStatComparison == 2) gItemInfoStatComparison = 0;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel.panelX, 1);
        return;
    case 4:
        detailRedrawRequestValue = 1;
        gItemInfoDetailPanel.panelX = gItemInfoDetailPanel.panelX + gItemInfoDetailPanel.scrollStep;
        gItemInfoState.detailRedrawRequested = detailRedrawRequestValue;
        scrollTarget = gItemInfoDetailPanel.scrollTarget;
        if (gItemInfoDetailPanel.panelX >= scrollTarget + gItemInfoDetailPanel.scrollStep) {
            gItemInfoDetailPanel.panelX = scrollTarget;
            ItemInfo_ClearDetailContent();
            gItemInfoDetailPanel.detailView = 0;
            gItemInfoDetailPanel.transitionState = 0;
            ItemInfo_RequestDetailView(gItemInfoDetailPanel.nextDetailView);
        } else {
            if (gItemInfoStatComparison == 2 && gItemInfoDetailPanel.nextDetailView != 2) gItemInfoStatComparison = 0;
        }
        Bg_SetSubScroll(3, 0x7e - gItemInfoDetailPanel.panelX, 1);
        return;
    }
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
