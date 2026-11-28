#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[0x8];
    u32 elementFlags;
} PartyMenuLearningElementFlagsPrefixView;

typedef struct {
    u32 textAddress;
    u16 itemOrAbilityId;
    u16 h6;
    u32 progressLimit : 8;
    u32 progressPercent : 8;
    u32 abilityLearned : 1;
    u32 b17 : 1;
    u32 progressDisplayRequested : 1;
} PartyMenuLearningDisplayRowView;

typedef struct {
    u8 labelTextureData[0x200];
    u8 paletteIndex : 8;
    u8 pad201[3];
    u32 textureUploadPending : 1;
    u8 pad208[0x208 - 0x208];
} PartyMenuLearningLabelTextureView;

typedef struct {
    u8 itemIconTextureData[0x80];
    u8 itemIconPaletteIndex : 8;
    u8 pad81[0x88 - 0x81];
} PartyMenuLearningIconStorageView;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
} PartyMenuLearningListColumnCountView;

typedef struct {
    u8 pad0[0x80];
    void *itemIconTexture;
    u8 pad84[0x5f4 - 0x84];
    u32 viewArgument0;
    u8 pad5f8[4];
    s32 viewArgument2;
    u16 nextViewCode;
} PartyMenuLearningContextPrefixView;

typedef struct {
    u8 pad0[0x1c];
    s16 xPosition;
    u16 h1e;
    u16 width;
    u16 height;
    u8 elementStorage[0x7c - 0x24];
    PartyMenuLearningListColumnCountView *listChild;
    u8 pad80[4];
    PartyMenuLearningContextPrefixView *context;
    u8 x88[0x204 - 0x88];
    u32 requestArgument0;
    u32 itemId;
    s32 requestArgument2;
    u8 pad210[0x218 - 0x210];
    u8 *rowStorage;
    u32 fl;
} PartyMenuItemLearningWindowView;

extern s32 PartyMenu_GetEntryMode(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void PartyMenu_EnsureAndClearWindowStorage(PartyMenuItemLearningWindowView *, s32);
extern PartyMenuLearningElementFlagsPrefixView *UiElement_FindById(void *, s32);
extern void PartyMenu_ShowSharedMessagePanelIfNeeded(PartyMenuItemLearningWindowView *);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *, u32);
extern u8 *PartyMenu_GetSelectedEntry(PartyMenuItemLearningWindowView *);
extern s32 ItemAbility_BuildLearningRows(u8 *, u32, s32, u8 *);
extern u32 _u32_div_f(u32, u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void JobLabel_CopyTexture(void *, u32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiImage_SetTexture(void *, void *);
extern void UiImage_QueueTextureUpload(void *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(void *, u32);
extern void UiText_SetString(void *, u32, s32);
extern s32 UiTextPanel_GetMinimumGroupY(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);

s32 PartyMenu_RefreshItemLearningPreview(PartyMenuItemLearningWindowView *previewWindow) {
    u8 *rowStorage;
    PartyMenuLearningDisplayRowView *displayRow;
    PartyMenuLearningLabelTextureView *labelTexture;
    s32 learningRowIndex;
    u8 *learningUnit;
    s32 learningRowCount;
    s32 learningRowByteOffset;
    void *itemIconElement;
    u16 abilityId;
    u32 encodedProgress;
    u16 windowHeight;
    if (PartyMenu_GetEntryMode() == 5) {
        UiTextPanel_SetGroupOffset(0, 0, 0);
    }
    PartyMenu_EnsureAndClearWindowStorage(previewWindow, 0x6f4);
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        UiElement_FindById(previewWindow->elementStorage, 0x22)->elementFlags |= 0x40000000;
    }
    if (previewWindow->requestArgument2 != -1) {
        previewWindow->context->viewArgument0 = previewWindow->requestArgument0;
        previewWindow->context->viewArgument2 = -1;
        previewWindow->context->nextViewCode = previewWindow->requestArgument2;
        PartyMenu_ShowSharedMessagePanelIfNeeded(previewWindow);
        UiTextPanel_SetPaletteFlashEnabledById(0x20, 0);
    } else {
        previewWindow->context->nextViewCode = 2;
    }
    previewWindow->fl &= ~0x400;
    rowStorage = previewWindow->rowStorage;
    displayRow = (PartyMenuLearningDisplayRowView *)(rowStorage + 0x6a0);
    displayRow->itemOrAbilityId = previewWindow->itemId;
    displayRow->textAddress = Msg_GetString(displayRow->itemOrAbilityId + 0x2af8, 0, 0);
    ((PartyMenuLearningIconStorageView *)rowStorage)->itemIconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(rowStorage, displayRow->itemOrAbilityId);
    learningUnit = PartyMenu_GetSelectedEntry(previewWindow);
    if (previewWindow->context->nextViewCode == 0x12 || previewWindow->context->nextViewCode == 0x13 || previewWindow->context->nextViewCode == 0x16) {
        learningUnit = 0;
    }
    learningRowCount = ItemAbility_BuildLearningRows(learningUnit, displayRow->itemOrAbilityId, 3, rowStorage + 0x6d0);
    displayRow = (PartyMenuLearningDisplayRowView *)(rowStorage + 0x6ac);
    learningRowIndex = 0;
    goto cond;
body: {
        learningRowByteOffset = learningRowIndex * 12;
        abilityId = *(u16 *)(rowStorage + learningRowByteOffset + 0x6d4);
        displayRow->itemOrAbilityId = abilityId;
        displayRow->textAddress = Msg_GetString(abilityId + 0xbb8, 0, 0);
        displayRow->progressLimit = *(u8 *)(rowStorage + learningRowByteOffset + 0x6da);
        if (learningUnit == 0) {
            if (*(u8 *)(rowStorage + learningRowByteOffset + 0x6d7) == 0) {
                displayRow->progressDisplayRequested = 1;
            }
            encodedProgress = 0;
        } else {
            displayRow->progressDisplayRequested = *(u8 *)(rowStorage + learningRowByteOffset + 0x6d8) != 0;
            encodedProgress = *(u8 *)(rowStorage + learningRowByteOffset + 0x6db);
        }
        if (encodedProgress & 0x80) {
            displayRow->abilityLearned = 1;
            displayRow->progressPercent = 100;
        } else {
            displayRow->progressPercent = _u32_div_f((encodedProgress & 0x7f) * 100, displayRow->progressLimit);
        }
        labelTexture = (PartyMenuLearningLabelTextureView *)(rowStorage + 0x88) + learningRowIndex;
        labelTexture->textureUploadPending = 1;
        labelTexture->paletteIndex = 0;
        MI_CpuFill8(labelTexture, 0, 0x200);
        if (*(u8 *)(rowStorage + learningRowByteOffset + 0x6d7) == 0) {
            JobLabel_CopyTexture(labelTexture, *(u8 *)(rowStorage + learningRowByteOffset + 0x6d9));
        }
        learningRowIndex++;
        displayRow++;
    }
cond:
    if (learningRowIndex < learningRowCount) goto body;
    UiList_ConfigureGrid(previewWindow->listChild, previewWindow->listChild->columnCount, learningRowCount, 0);
    itemIconElement = UiElement_FindById(previewWindow->elementStorage, 0x13);
    UiImage_SetTexture(itemIconElement, previewWindow->context->itemIconTexture);
    UiImage_QueueTextureUpload(itemIconElement, 0, rowStorage, 0x80);
    UiImage_SetPaletteIndex(itemIconElement, ((PartyMenuLearningIconStorageView *)rowStorage)->itemIconPaletteIndex);
    UiText_SetString(UiElement_FindById(previewWindow->elementStorage, 0x14), *(u32 *)(rowStorage + 0x6a0), 0);
    windowHeight = previewWindow->height;
    UiObj_SetRect(previewWindow, previewWindow->xPosition, UiTextPanel_GetMinimumGroupY(0) - windowHeight - 1, previewWindow->width, windowHeight);
    UiList_RebuildHitRects(previewWindow->listChild, previewWindow->x88, 0xffff, 0);
    return 0;
}

#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
