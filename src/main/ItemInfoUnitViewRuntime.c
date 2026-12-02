#include "menu_graphics_scene_task.h"
#include "item_data.h"
#include "menu_graphics_resource.h"

typedef struct {
    u8 pageIndex;
    u8 pageCount;
    u8 reserved02[2];
    u16 itemId;
    u8 reserved06[2];
    u32 viewKind;
    u32 sharedGraphicsData;
    u32 abilityProgressPointers;
    u32 selectedUnit;
    u32 abilityProgressLimits;
    u32 abilityCategory;
    u32 taskActive;
    u32 abilityRows;
    u32 unitTypeEquipmentPermissionViewActive;
    u32 shutdownRequested;
    u32 textRedrawRequested;
    u32 detailRedrawRequested;
    u32 fullRefreshRequested;
    u32 ready;
} ItemInfoUnitViewState;

typedef struct {
    u32 detailView;
    u32 reserved04;
    u32 transitionState;
} ItemInfoDetailPanelPrefix;

typedef struct {
    u16 firstValue;
    u16 secondValue;
} ItemInfoComparisonStatPair;

typedef union {
    s16 values[8];
    ItemInfoComparisonStatPair pairs[4];
} ItemInfoComparisonStatStorage;

typedef struct {
    u32 rememberedDetailView;
    u32 firstUnitLabelObjectId;
    u32 secondUnitLabelObjectId;
    u8 highlightedEquipmentSlot;
} ItemInfoRememberedViewPrefix;

ItemInfoUnitViewState gItemInfoState;

extern ItemInfoDetailPanelPrefix gItemInfoDetailPanel;
extern ItemInfoRememberedViewPrefix gItemInfoRememberedDetailView;
extern u32 gItemInfoStatComparison;
extern ItemInfoComparisonStatStorage gItemInfoComparisonStats;

extern s32 ItemInfo_RequestUnitTransition(s32 unit, s32 selectItemView);
extern void ItemInfo_SetAbilityCategory(u32 abilityCategory);
extern s32 MenuTransition_Start(u32 transitionMode, void *taskContext);

#pragma opt_lifetimes off

typedef struct { u16 learningProgressSum; u16 learningLimitSum; s16 equipmentStats[8]; } UnitStatsScratch;

extern MenuGraphicsSpriteResource gItemInfoSpriteLoad;
extern s16 gItemInfoViewLayoutPrefix[];

extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern s32 MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 xTranslation, s32 yTranslation, s32 priority, s32 colorMode, s32 paletteOverride, s32 objMode);
extern void MenuGraphics_QueueSubOam(void);
extern void ItemInfo_DrawNumber(s32 signedMode, s32 value, s32 maxDigits, s32 rightX, s32 yPosition, s32 digitSpacing, s32 showLeadingZeros, s32 glyphBankSelector, s32 paletteOverride, s32 priority, s32 useOverflowGlyphs);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern u32 ItemInfo_GetUnitStatsIconIndex(u32 o);
extern void ItemInfo_UploadStatTilemap(u32 tilemapIndex);
extern void Unit_CalculateEquipmentStats(void *equipmentStatsOut, u32 unit, u32 equipmentOverride);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 SaveData_GetByteVariable(u32 variableId);
extern void Unit_SummarizeAbilityGroupLearning(u32 unit, u32 abilityGroupId, void *learningTotalsOut);
extern void ItemInfo_DrawSprites(u32 refreshOamRange);

static inline s32 valid(u32 itemId) { if (itemId != 0 && itemId < 0x19c) return 1; return 0; }

#define C gItemInfoViewLayoutPrefix

#define BLK(fld, sp0, last) \
    if (itemRecord->fld != 0) ItemInfo_DrawNumber(0, itemRecord->fld, 3, C[0x2a / 2], C[sp0 / 2], C[0xa / 2], 0, 1, last, 0, 0);

#define BUF(j, sp0) \
    ItemInfo_DrawNumber(0, statScratch.equipmentStats[j], 3, C[0x2a / 2], C[sp0 / 2], C[0xa / 2], 0, 1, -1, 0, 0);

#define DLT(j, sp0) \
    statScratch.equipmentStats[j] = comparisonStats[j] - statScratch.equipmentStats[j]; \
    ItemInfo_DrawNumber(1, statScratch.equipmentStats[j], 4, (s16)(C[0x2a / 2] + C[0xa / 2] * 4), C[sp0 / 2], C[0xa / 2], 0, 1, -1, 0, 0);

void ItemInfo_DrawUnitStats(void)
{
    UnitStatsScratch statScratch;
    ItemDataRecord *itemRecord;
    s32 renderValue;
    s32 scaledValue;
    u32 unit;
    u32 itemId;
    SubOam_ClearRange(0, -1);
    renderValue = (s16)Unit_GetProperty(gItemInfoState.selectedUnit, 7);
    ItemInfo_DrawNumber(0, renderValue, 2, C[0xe / 2], C[0x10 / 2], C[8 / 2], 1, 1, 4, 0, 0);
    renderValue = ItemInfo_GetUnitStatsIconIndex(gItemInfoState.selectedUnit) + 0x1d;
    MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + renderValue, 0x80, 0x60, 1, 0, -1, 0);
    { s32 statValue = Unit_GetProperty(gItemInfoState.selectedUnit, 0xe);
    ItemInfo_DrawNumber(0, (s16)statValue, 2, C[0x12 / 2], C[0x14 / 2], C[8 / 2], 0, 0, -1, 0, 0); }
    renderValue = (s16)Unit_GetProperty(gItemInfoState.selectedUnit, 0xf);
    ItemInfo_DrawNumber(0, renderValue, 2, C[0x16 / 2], C[0x18 / 2], C[8 / 2], 0, 0, -1, 0, 0);
    scaledValue = (s16)renderValue * 0x45;
    MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x2a, (s16)(scaledValue / 99 + 0x3b), 0x60, 3, 0, -1, 0);
    renderValue = (s16)Unit_GetProperty(gItemInfoState.selectedUnit, 0x10);
    ItemInfo_UploadStatTilemap(renderValue);
    if (gItemInfoDetailPanel.detailView == 4) goto fin;
    if (gItemInfoDetailPanel.detailView == 3) {
        itemRecord = 0;
        itemId = gItemInfoState.itemId;
        if (valid(itemId)) itemRecord = ItemData_GetRecord(itemId);
        if (itemRecord == 0) goto fin;
        BLK(unk_19, 0x2e, -1)
        BLK(unk_1a, 0x30, -1)
        BLK(unk_18, 0x32, -1)
        BLK(unk_17, 0x34, -1)
        BLK(unk_13, 0x36, -1)
        BLK(unk_14, 0x38, -1)
        BLK(unk_15, 0x3a, -1)
        BLK(unk_16, 0x3c, -1)
        goto fin;
    }
    if (gItemInfoStatComparison != 2) {
        Unit_CalculateEquipmentStats(statScratch.equipmentStats, gItemInfoState.selectedUnit, 0);
        BUF(4, 0x2e)
        BUF(5, 0x30)
        BUF(6, 0x32)
        BUF(7, 0x34)
        BUF(0, 0x36)
        BUF(1, 0x38)
        BUF(2, 0x3a)
        BUF(3, 0x3c)
    }
    if (gItemInfoStatComparison != 1 && gItemInfoStatComparison != 3) goto not13;
    {
    s16 *comparisonStats = gItemInfoComparisonStats.values;
    if (gItemInfoStatComparison == 3) MI_CpuFill8(statScratch.equipmentStats, 0, 0x10);
    DLT(4, 0x2e)
    DLT(5, 0x30)
    DLT(6, 0x32)
    DLT(7, 0x34)
    DLT(0, 0x36)
    DLT(1, 0x38)
    DLT(2, 0x3a)
    DLT(3, 0x3c)
    }
    goto fin;
not13:
    if (gItemInfoStatComparison == 2) {
        itemRecord = 0;
        itemId = gItemInfoState.itemId;
        if (itemId != 0) { if (valid(itemId)) itemRecord = ItemData_GetRecord(itemId); }
        if (itemRecord == 0) goto fin;
        BLK(unk_19, 0x2e, 0xd)
        BLK(unk_1a, 0x30, 0xd)
        BLK(unk_18, 0x32, 0xd)
        BLK(unk_17, 0x34, 0xd)
        renderValue = itemRecord->unk_13;
        if (gItemInfoState.itemId == 0x3f) renderValue = (s16)(renderValue + SaveData_GetByteVariable(5));
        if (renderValue > 0) ItemInfo_DrawNumber(0, renderValue, 3, C[0x2a / 2], C[0x36 / 2], C[0xa / 2], 0, 1, 0xd, 0, 0);
        renderValue = itemRecord->unk_14;
        if (gItemInfoState.itemId == 0x152) renderValue = (s16)(renderValue + SaveData_GetByteVariable(6));
        if (renderValue > 0) ItemInfo_DrawNumber(0, renderValue, 3, C[0x2a / 2], C[0x38 / 2], C[0xa / 2], 0, 1, 0xd, 0, 0);
        BLK(unk_15, 0x3a, 0xd)
        BLK(unk_16, 0x3c, 0xd)
    }
fin:
    unit = gItemInfoState.selectedUnit;
    Unit_SummarizeAbilityGroupLearning(unit, Unit_GetProperty(unit, 0xa) & 0xff, &statScratch.learningProgressSum);
    MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.lists + 0x29, (s16)(_s32_div_f(statScratch.learningProgressSum * 0x5e, statScratch.learningLimitSum) + 0x22), 0x60, 3, 0, -1, 0);
    ItemInfo_DrawSprites(0);
    MenuGraphics_QueueSubOam();
}
#pragma opt_lifetimes reset
#undef C
#undef BLK
#undef BUF
#undef DLT

extern void ItemInfo_PrepareView();
extern void ItemInfo_LoadViewGraphics(u32 viewSelector, MenuGraphicsTaskYieldContextPrefix *yieldContext);
extern void ItemInfo_RequestDetailView(u32 detailView);
extern void ItemInfo_UpdateDetailTransition(void);
extern void ItemInfo_UpdateUnitLabels(void);
extern void ItemInfo_RebuildDetailContent(u32 detailMode);

void ItemInfo_RunUnitViewTask(MenuGraphicsTaskYieldContextPrefix *task)
{
    gItemInfoState.viewKind = 1;
    ItemInfo_PrepareView();
    MI_CpuFill8(&gItemInfoStatComparison, 0, 0x14);
    gItemInfoState.taskActive = 1;
    ItemInfo_LoadViewGraphics(0, task);
    if (gItemInfoState.selectedUnit != 0) {
        ItemInfo_RequestDetailView(gItemInfoRememberedDetailView.rememberedDetailView);
    }
    goto cond;
body:
    ItemInfo_UpdateDetailTransition();
    if (gItemInfoState.fullRefreshRequested != 0) {
        gItemInfoState.fullRefreshRequested = 0;
        gItemInfoState.pageIndex = 0;
        gItemInfoState.pageCount = 0;
        ItemInfo_UpdateUnitLabels();
        ItemInfo_RebuildDetailContent(gItemInfoDetailPanel.detailView);
        ItemInfo_DrawUnitStats();
    } else if (gItemInfoState.detailRedrawRequested != 0) {
        gItemInfoState.detailRedrawRequested = 0;
        ItemInfo_DrawSprites(1);
    } else if (gItemInfoState.textRedrawRequested != 0) {
        gItemInfoState.textRedrawRequested = 0;
        ItemInfo_RebuildDetailContent(gItemInfoDetailPanel.detailView);
        ItemInfo_DrawSprites(1);
    }
    task->yieldToScheduler(1);
cond:
    if (gItemInfoState.shutdownRequested == 0) goto body;
    gItemInfoState.taskActive = 0;
}

void ItemInfo_StartUnitViewTask(void)
{
    Task_Create(3, (u32)ItemInfo_RunUnitViewTask, 0x1000, 0xbc);
}

extern void ItemInfo_ReleaseViewGraphics(void);
extern void ItemInfo_ResetDetailPanel(void);
extern void ItemInfo_ClearUnitLabels(void);
extern void Bg_ConfigureSubLayout(s32 mode);
extern void ResourceHeap_Free(s32 heapId, u32 address);
extern void ItemInfo_ReleaseItemIconTiles(void);

void ItemInfo_StopUnitView(void)
{
    u32 ownedBuffer;
    gItemInfoState.shutdownRequested = 1;
    gItemInfoState.selectedUnit = 0;
    ItemInfo_ReleaseViewGraphics();
    ItemInfo_ResetDetailPanel();
    ItemInfo_ClearUnitLabels();
    Bg_ConfigureSubLayout(0);
    ownedBuffer = gItemInfoState.abilityRows;
    if (ownedBuffer != 0) {
        ResourceHeap_Free(4, ownedBuffer);
        gItemInfoState.abilityRows = 0;
    }
    ownedBuffer = gItemInfoState.abilityProgressPointers;
    if (ownedBuffer != 0) {
        ResourceHeap_Free(4, ownedBuffer);
        gItemInfoState.abilityProgressPointers = 0;
    }
    ownedBuffer = gItemInfoState.abilityProgressLimits;
    if (ownedBuffer != 0) {
        ResourceHeap_Free(4, ownedBuffer);
        gItemInfoState.abilityProgressLimits = 0;
    }
    ItemInfo_ReleaseItemIconTiles();
}

void ItemInfo_RequestUnitViewTransition(u32 unit)
{
    MenuTransition_Start(0, 0);
    gItemInfoState.selectedUnit = unit;
}

void ItemInfo_RequestMenuRestoreAfterUnitView(void)
{
    MenuTransition_Start(1, 0);
}

extern void ItemInfo_RequestRefresh();

void ItemInfo_SetUnit(u32 unit)
{
    if (gItemInfoState.selectedUnit != unit) {
        ItemInfo_RequestRefresh();
    }
    gItemInfoState.selectedUnit = unit;
}

void ItemInfo_ShowEquipment(u32 equipmentSlot)
{
    ItemInfo_RequestDetailView(1);
    gItemInfoRememberedDetailView.highlightedEquipmentSlot = equipmentSlot;
    if ((s32)equipmentSlot >= 5) {
        gItemInfoRememberedDetailView.highlightedEquipmentSlot = 4;
    }
}

void ItemInfo_ShowAbilityCategory(u32 abilityCategory)
{
    ItemInfo_RequestDetailView(4);
    ItemInfo_SetAbilityCategory(abilityCategory);
}

extern void Sound_PlayMenuEffect(s32 effectId);

void ItemInfo_NextAbilityPage(void)
{
    if (gItemInfoDetailPanel.detailView == 4 && gItemInfoDetailPanel.transitionState == 2) {
        if (gItemInfoState.pageCount > 1) {
            if (gItemInfoState.pageIndex >= gItemInfoState.pageCount - 1) {
                gItemInfoState.pageIndex = 0;
            } else {
                gItemInfoState.pageIndex = gItemInfoState.pageIndex + 1;
            }
            gItemInfoState.textRedrawRequested = 1;
            Sound_PlayMenuEffect(8);
        }
    }
}

void ItemInfo_PreviousAbilityPage(void)
{
    if (gItemInfoDetailPanel.detailView == 4 && gItemInfoDetailPanel.transitionState == 2) {
        if (gItemInfoState.pageCount > 1) {
            if (gItemInfoState.pageIndex == 0) {
                gItemInfoState.pageIndex = gItemInfoState.pageCount - 1;
            } else {
                gItemInfoState.pageIndex = gItemInfoState.pageIndex - 1;
            }
            gItemInfoState.textRedrawRequested = 1;
            Sound_PlayMenuEffect(8);
        }
    }
}

void ItemInfo_SetComparisonItem(u16 itemId)
{
    if (gItemInfoState.itemId != itemId) {
        ItemInfo_RequestRefresh();
    }
    gItemInfoState.itemId = itemId;
    if (gItemInfoStatComparison == 0 && gItemInfoDetailPanel.detailView == 2) {
        gItemInfoStatComparison = 2;
        ItemInfo_RequestRefresh();
    }
}

u16 ItemInfo_GetItem(void)
{
    return gItemInfoState.itemId;
}

void ItemInfo_SetAbilityCategory(u32 abilityCategory)
{
    if (gItemInfoState.abilityCategory == abilityCategory) return;
    gItemInfoState.textRedrawRequested = 1;
    gItemInfoState.abilityCategory = abilityCategory;
    gItemInfoState.pageIndex = 0;
    gItemInfoState.pageCount = 0;
}

s32 ItemInfo_RequestUnitTransitionForCurrentView(s32 unit)
{
    s32 viewKind = gItemInfoState.viewKind;
    if (viewKind == 2) {
        return ItemInfo_RequestUnitTransition(unit, 1);
    }
    if (viewKind != 1) {
        return 0;
    }
    return ItemInfo_RequestUnitTransition(unit, 0);
}

s32 ItemInfo_RequestUnitTransition(s32 unit, s32 selectItemView)
{
    s32 transitionStartResult;
    if (gItemInfoState.unitTypeEquipmentPermissionViewActive == 0) {
        return 0;
    }
    if (selectItemView != 0) {
        transitionStartResult = MenuTransition_Start(8, 0);
    } else {
        transitionStartResult = MenuTransition_Start(0x10, 0);
    }
    ItemInfo_SetUnit(unit);
    return transitionStartResult;
}

s32 ItemInfo_RequestUnitToItemViewTransition(u16 itemId)
{
    gItemInfoState.itemId = itemId;
    return MenuTransition_Start(0x11, 0);
}

s32 ItemInfo_RequestItemToUnitViewTransition(s32 unit)
{
    s32 transitionStartResult = MenuTransition_Start(0x12, 0);
    ItemInfo_SetUnit(unit);
    return transitionStartResult;
}

void ItemInfo_PreviewEquipmentStats(u32 equipmentOverride)
{
    if (gItemInfoStatComparison != 1) {
        ItemInfo_RequestRefresh();
    }
    gItemInfoStatComparison = 1;
    Unit_CalculateEquipmentStats(gItemInfoComparisonStats.values, gItemInfoState.selectedUnit, equipmentOverride);
}

void ItemInfo_ClearStatComparison(void)
{
    if (gItemInfoStatComparison != 0) {
        ItemInfo_RequestRefresh();
    }
    MI_CpuFill8(&gItemInfoStatComparison, 0, 0x14);
}

void ItemInfo_SetComparisonStats(ItemInfoComparisonStatPair *statsInput)
{
    u32 pairCount;
    ItemInfoComparisonStatPair *comparisonStats;
    ItemInfo_RequestRefresh();
    gItemInfoStatComparison = 3;
    comparisonStats = gItemInfoComparisonStats.pairs;
    pairCount = 4;
    do {
        u32 firstValue = statsInput->firstValue;
        u32 secondValue = statsInput->secondValue;
        statsInput++;
        pairCount--;
        comparisonStats->firstValue = firstValue;
        comparisonStats->secondValue = secondValue;
        comparisonStats++;
    } while (pairCount != 0);
}
