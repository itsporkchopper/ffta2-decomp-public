#include "ui_transition_preset.h"
#include "pad.h"
#include "ui_object.h"
#include "ui_list.h"

const UiTransitionPreset gItemMenuAbilityPreviewTransitions = {{
    {6, 128, 0, 0, 0},
    {6, 128, 0, 0, 0},
}};


typedef struct {
    u8 unknown[8];
    s32 state;
} ItemAbilityPreviewSchedulerTask;

typedef struct {
    u32 layoutResourceAddress;
    u32 jobLabelTexture;
    u32 itemIconTexture;
    ItemAbilityPreviewSchedulerTask *task;
    u32 previewPanelAddress;
    u16 itemId;
} ItemAbilityPreviewContext;

ItemAbilityPreviewContext *gItemMenuAbilityPreviewContext;

void ItemMenu_RunAbilityPreviewTask(ItemAbilityPreviewSchedulerTask *task);
extern void *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);

extern void *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 unusedParameter, s32 fromFront);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void Mem_Free(void *allocation);
extern u32 UiResource_AreLoadsComplete(void);
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetString(void *textElement, u32 textAddress, u32);
extern void UiImage_SetTexture(void *imageElement, u32 textureAddress);
extern void UiImage_QueueTextureUpload(void *imageElement, u32 uploadIndex, void *source, u32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, u32 paletteIndex);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 slotBlockCount);
extern void UiObj_SetHitTestEnabled(u32 objectAddress, u32 enabled);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);

void ItemMenu_EnsureAbilityPreviewContext(void)
{
    ItemAbilityPreviewContext *context;
    if (gItemMenuAbilityPreviewContext != 0) {
        return;
    }
    context = Mem_AllocFromHeap(5, sizeof(*context), 2, 1);
    gItemMenuAbilityPreviewContext = context;
    MI_CpuFill8(context, 0, sizeof(*context));
}

extern void UiTexture_Release(u32 textureResource);
extern void UiResource_FreeLoadedData(u32 resourceData);

void ItemMenu_FreeAbilityPreviewContext(void)
{
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    if (context == 0) {
        return;
    }
    UiTexture_Release(context->jobLabelTexture);
    UiTexture_Release(context->itemIconTexture);
    UiResource_FreeLoadedData(context->layoutResourceAddress);
    context->layoutResourceAddress = 0;
    Mem_Free(gItemMenuAbilityPreviewContext);
    gItemMenuAbilityPreviewContext = 0;
}

typedef struct {
    u32 f0;
    u32 resourceNameAddress;
    u8 allocationMode;
    u8 firstTexturePreloadSelector;
} ItemAbilityPreviewLoadDescriptor;

extern char gItemMenuAbilityPreviewDslNameStorage[];
extern u8 gItemMenuAbilityPreviewTextureKeyStorage[];
extern void UiDsl_InitLoadDescriptor(void *descriptor);
extern u32 UiDsl_SubmitLoadDescriptor(void *descriptor);
extern u32 JobLabel_GetOrCreateTextureCacheEntry(u32 textureFlags);
extern u32 ItemIcon_CreateTextureStrip(void *name, u32 rowCount, u32 textureFlags);

void ItemMenu_LoadAbilityPreviewResources(void)
{
    ItemAbilityPreviewLoadDescriptor loadDescriptor;
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    if (context == 0) {
        return;
    }
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.resourceNameAddress = (u32)gItemMenuAbilityPreviewDslNameStorage;
    loadDescriptor.allocationMode = 2;
    loadDescriptor.firstTexturePreloadSelector = 3;
    context->layoutResourceAddress = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    context->jobLabelTexture = JobLabel_GetOrCreateTextureCacheEntry(3);
    context->itemIconTexture = ItemIcon_CreateTextureStrip(gItemMenuAbilityPreviewTextureKeyStorage, 1, 3);
}

u32 ItemMenu_PollAbilityPreviewLoads(void)
{
    return UiResource_AreLoadsComplete();
}


void ItemMenu_StartAbilityPreviewTask(u16 itemId)
{
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    if (context == 0) {
        return;
    }
    context->itemId = itemId;
    if (context->task != 0) {
        return;
    }
    context->task = Task_Create(5, (u32)ItemMenu_RunAbilityPreviewTask, 0, 0xb1);
    context->task->state = 0;
}


u32 ItemMenu_IsAbilityPreviewTaskIdle(void)
{
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    if (context == 0) {
        return 1;
    }
    switch ((u32)context->task) {
    default:
        return 0;
    case 0:
        return 1;
    }
}

typedef struct {
    u8 pad[0x7c];
    UiList *abilityList;
    u8 pad2[0x1d7 - 0x80];
    u8 inputEnableRequested;
} ItemAbilityPreviewInputWindowView;


void ItemMenu_SetAbilityPreviewInputEnabled(u32 enabled)
{
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    ItemAbilityPreviewInputWindowView *previewPanel;
    if (context == 0 || (previewPanel = (ItemAbilityPreviewInputWindowView *)context->previewPanelAddress) == 0) {
        return;
    }
    if (previewPanel->abilityList != 0) {
        previewPanel->abilityList->inputEnabled = enabled;
    }
    ((ItemAbilityPreviewInputWindowView *)context->previewPanelAddress)->inputEnableRequested = enabled != 0;
}

typedef struct {
    u8 pad[0x1d2];
    u16 lastLifecycleMessageId;
} ItemAbilityPreviewBusyWindowView;


u32 ItemMenu_IsAbilityPreviewBusy(void)
{
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    ItemAbilityPreviewBusyWindowView *previewPanel;
    if (ItemMenu_IsAbilityPreviewTaskIdle() != 0) {
        return 0;
    }
    if (context == 0 || (previewPanel = (ItemAbilityPreviewBusyWindowView *)context->previewPanelAddress) == 0) {
        return 0;
    }
    switch (previewPanel->lastLifecycleMessageId) {
    case 2:
    case 5:
        return 0;
    }
    return 1;
}

typedef struct {
    u32 abilityNameAddress;
    u32 f4;
    u32 progressLimit : 8;
    u32 imageWidthPercent : 8;
    s32 c : 1;
    s32 e : 1;
    s32 showsProgress : 1;
} ItemAbilityPreviewRowValues;

typedef struct {
    u8 buf[0x200];
    u8 paletteIndex;
    u8 pad[3];
    s32 textureUploadPending : 1;
} ItemAbilityPreviewRowStorage;

typedef struct {
    u8 pad0[0x7c];
    u32 abilityListAddress;
    u8 *previewStorage;
    u32 f84;
    u32 jobLabelTexture;
} ItemAbilityPreviewRowWindow;

extern void UiList_UpdateSelectedRowMarker(u32 listWidget, u32 unused, u32 itemIndex);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern u32 AbilityProgress_GetDisplayValue(u32 progressValue);
extern void UiNumber_SetValue(void *numberElement, u32 formatFlags, u32 value);
extern void UiElement_SetAssociatedImageWidthPercent(void *element, u32 widthPercent);

u32 ItemMenu_DrawAbilityPreviewRow(ItemAbilityPreviewRowWindow *previewPanel, u32 elementStorage, u32 cellContext, u32 itemIndex)
{
    UiElement *element;
    UiElement *p;
    ItemAbilityPreviewRowValues *displayRow;
    ItemAbilityPreviewRowStorage *labelTexture;
    u32 progressVisible;
    u32 rowElementStorage = elementStorage;

    displayRow = &((ItemAbilityPreviewRowValues *)(previewPanel->previewStorage + 0x6a0))[itemIndex + 1];
    labelTexture = &((ItemAbilityPreviewRowStorage *)(previewPanel->previewStorage + 0x88))[itemIndex];
    progressVisible = displayRow->showsProgress;
    if (displayRow->c != 0) {
        progressVisible = 0;
    }
    UiList_UpdateSelectedRowMarker(previewPanel->abilityListAddress, cellContext, itemIndex);
    UiText_SetString(UiElement_FindById((void *)rowElementStorage, 0xc), displayRow->abilityNameAddress, 0);
    element = UiElement_FindById((void *)rowElementStorage, 0xd);
    UiElement_SetVisibleWithChildren(element, progressVisible);
    if (progressVisible != 0) {
        UiNumber_SetValue(element, 0, AbilityProgress_GetDisplayValue(displayRow->progressLimit));
    }
    element = UiElement_FindById((void *)rowElementStorage, 5);
    UiElement_SetVisibleWithChildren(element, progressVisible);
    if (progressVisible != 0) {
        UiElement_SetAssociatedImageWidthPercent(element, displayRow->imageWidthPercent);
    }
    element = UiElement_FindById((void *)rowElementStorage, 0x11);
    if (labelTexture->textureUploadPending != 0) {
        UiImage_SetTexture(element, previewPanel->jobLabelTexture);
        UiImage_QueueTextureUpload(element, 0, labelTexture, 0x200);
        labelTexture->textureUploadPending = 0;
    }
    UiImage_SetPaletteIndex(element, labelTexture->paletteIndex);
    element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
    p = UiElement_FindById((void *)rowElementStorage, 0x18);
    p->visible = displayRow->c;
    return 1;
}


typedef struct {
    UiObj base;
    u32 abilityListAddress;
    u32 previewStorageAddress;
    u32 itemIconTexture;
    u32 jobLabelTexture;
    u8 pad1[0x1d0 - 0x8c];
    u16 itemId;
    u16 lastLifecycleMessageId;
    u16 helpMessageId;
    u8 helpWaitState;
    u8 inputEnableRequested;
} ItemAbilityPreviewInitializationPrefixView;


extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, u32 layoutId, void *parentObject);
extern void UiList_SetItemDrawCallback(u32 listAddress, void *drawCallback);
extern void UiObj_ConfigureTransitions(void *object, const UiTransitionPreset *descriptors);

void ItemMenu_InitializeAbilityPreview(ItemAbilityPreviewInitializationPrefixView *previewPanel)
{
    UiLayoutHeader *layoutRect;
    layoutRect = (UiLayoutHeader *)gItemMenuAbilityPreviewContext->layoutResourceAddress;
    previewPanel->itemId = gItemMenuAbilityPreviewContext->itemId;
    previewPanel->jobLabelTexture = gItemMenuAbilityPreviewContext->jobLabelTexture;
    previewPanel->itemIconTexture = gItemMenuAbilityPreviewContext->itemIconTexture;
    previewPanel->helpMessageId = 0xffff;
    previewPanel->inputEnableRequested = 1;
    if (previewPanel != 0) {
        UiElements_SetTextBufferSlotBlockCount(&previewPanel->base.elementStorage, 0);
    }
    if (previewPanel == 0) {
        layoutRect = 0;
    } else {
        layoutRect = UiElements_BuildFromLayout(&previewPanel->base.elementStorage, layoutRect, 0x10, previewPanel);
    }
    previewPanel->abilityListAddress = (u32)((UiChildListElement *)UiElement_FindById(&previewPanel->base.elementStorage, 0xb))->childList;
    UiObj_SetHitTestEnabled(previewPanel->abilityListAddress, 0);
    UiList_SetItemDrawCallback(previewPanel->abilityListAddress, ItemMenu_DrawAbilityPreviewRow);
    UiObj_ConfigureTransitions(previewPanel, &gItemMenuAbilityPreviewTransitions);
    UiObj_SetRect(previewPanel, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
}

#pragma push
typedef struct {
    u32 itemNameAddress;
    u16 itemId;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 b10;
    u8 b11;
} ItemAbilityPreviewRebuildRow;


typedef struct {
    u32 abilityNameAddress;
    u16 abilityId;
    u16 pad;
    u32 progressLimit : 8;
    u32 mid : 10;
    u32 showsProgress : 1;
} ItemAbilityPreviewDisplayRowView;

typedef struct {
    u8 labelTextureData[0x200];
    u8 paletteIndex : 8;
    u8 pad1[3];
    u32 textureUploadPending : 1;
} ItemAbilityPreviewLabelTextureView;

typedef struct {
    u8 pad[0x80];
    u8 itemIconPaletteIndex : 8;
    u8 pad1[7];
    ItemAbilityPreviewLabelTextureView labelTextures[3];
    u8 pad2[0x6a0 - 0x88 - 3 * 0x208];
    ItemAbilityPreviewRebuildRow rows[16];
} ItemAbilityPreviewItemIdView;



typedef struct {
    u8 pad[0x7c];
    void *f7c;
    ItemAbilityPreviewItemIdView *f80;
    u32 f84;
} ItemAbilityPreviewRebuildValues;

typedef struct {
    s16 f1c;
    u16 pad;
} ItemAbilityPreviewRebuildSourceView;

typedef struct {
    UiObj base;
    UiList *abilityList;
    ItemAbilityPreviewItemIdView *previewStorage;
    u32 itemIconTexture;
    u8 f88[0x8c - 0x88];
    u8 hitRects[0x1d0 - 0x8c];
    u16 itemId;
    u8 pad2[6 - 2];
    s8 helpWaitState;
} ItemAbilityPreviewPanelPrefixView;

extern u32 Msg_GetString();
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex();
extern s32 ItemAbility_BuildLearningRows();
extern void JobLabel_CopyTexture();
extern void UiList_ConfigureGrid();
extern void UiElements_RebuildTextBuffers();
extern s32 UiTextPanel_GetStateById();
extern void UiTextPanel_Show();
extern s32 UiTextPanel_GetMinimumGroupY();
extern void UiList_InitHitRects();

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void ItemMenu_RebuildAbilityPreview(ItemAbilityPreviewPanelPrefixView *previewPanel)
{
    ItemAbilityPreviewItemIdView *previewStorage;
    ItemAbilityPreviewRebuildRow *itemHeaderRow;
    ItemAbilityPreviewDisplayRowView *displayRow;
    ItemAbilityPreviewLabelTextureView *labelTexture;
    s32 i;
    s32 learningRowCount;
    s32 learningRowByteOffset;

    previewPanel->previewStorage = Mem_AllocFromHeap(5, 0x6f4, 2, 0);
    MI_CpuFill8(previewPanel->previewStorage, 0, 0x6f4);
    previewStorage = previewPanel->previewStorage;
    itemHeaderRow = previewStorage->rows;
    itemHeaderRow->itemId = previewPanel->itemId;
    itemHeaderRow->itemNameAddress = Msg_GetString((u16)(itemHeaderRow->itemId + 0x2af8), 0, 0);
    previewStorage->itemIconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(previewStorage, itemHeaderRow->itemId);
    learningRowCount = ItemAbility_BuildLearningRows(0, itemHeaderRow->itemId, 3, &previewStorage->rows[4]);
    displayRow = (ItemAbilityPreviewDisplayRowView *)&previewStorage->rows[1];
    i = 0;
    goto cond;
body:
    {
        learningRowByteOffset = i * 12;
        displayRow->abilityId = *(u16 *)((u8 *)previewStorage + learningRowByteOffset + 0x6d4);
        displayRow->abilityNameAddress = Msg_GetString((u16)(displayRow->abilityId + 0x3b8 + 0x800), 0, 0);
        displayRow->progressLimit = *((u8 *)previewStorage + learningRowByteOffset + 0x6da);
        labelTexture = &previewStorage->labelTextures[i];
        labelTexture->textureUploadPending = 1;
        labelTexture->paletteIndex = 0;
        MI_CpuFill8(labelTexture, 0, 0x200);
        if (*((u8 *)previewStorage + learningRowByteOffset + 0x6d7) == 0) {
            displayRow->showsProgress = 1;
            JobLabel_CopyTexture(labelTexture, *((u8 *)previewStorage + learningRowByteOffset + 0x6d9));
        }
        i++;
        displayRow++;
    }
cond:
    if (i < learningRowCount) goto body;
    UiList_ConfigureGrid(previewPanel->abilityList, previewPanel->abilityList->columnCount, (s16)learningRowCount, 0);
    learningRowCount = (s32)(previewPanel->abilityList ? previewPanel->abilityList->renderObject : 0);
    if (learningRowCount != 0) UiElements_SetTextBufferSlotBlockCount(&((UiObj *)learningRowCount)->elementStorage, 0x18);
    learningRowCount = (s32)(previewPanel->abilityList ? previewPanel->abilityList->renderObject : 0);
    if (learningRowCount != 0) UiElements_RebuildTextBuffers(&((UiObj *)learningRowCount)->elementStorage);
    if (UiTextPanel_GetStateById(0x48) != 4) {
        UiTextPanel_Show(0, 0x48, 0x233b, 0);
    }
    displayRow = (ItemAbilityPreviewDisplayRowView *)UiElement_FindById(&previewPanel->base.elementStorage, 0x13);
    UiImage_SetTexture(displayRow, previewPanel->itemIconTexture);
    UiImage_QueueTextureUpload(displayRow, 0, previewStorage, 0x80);
    UiImage_SetPaletteIndex(displayRow, previewStorage->itemIconPaletteIndex);
    displayRow = (ItemAbilityPreviewDisplayRowView *)UiElement_FindById(&previewPanel->base.elementStorage, 0x14);
    UiText_SetString(displayRow, previewStorage->rows[0].itemNameAddress, 0);
    i = previewPanel->base.heightBits;
    UiObj_SetRect(previewPanel, previewPanel->base.x, (s16)(UiTextPanel_GetMinimumGroupY(0) - i - 1), previewPanel->base.widthBits, i);
    UiList_InitHitRects(previewPanel->abilityList, previewPanel->hitRects, 0xffff, 0);
    if (previewPanel->abilityList != 0) previewPanel->abilityList->outsideTouchCancelEnabled = 1;
    if (previewPanel->abilityList != 0) previewPanel->abilityList->inputEnabled = 0;
    previewPanel->helpWaitState = 6;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma pop

typedef struct {
    u16 contentId;
    u8 b2;
    s8 windowVerticalOffset;
    u8 isMessage : 1;
    u8 b5;
} ItemAbilityPreviewHelpRequest;

typedef struct {
    u8 pad[0x1d4];
    u16 currentHelpMessageId;
} ItemAbilityPreviewHelpWindow;

extern s32 HelpWindow_IsClosed();
extern s32 HelpWindow_IsReady();
extern void Sound_PlayMenuEffect();
extern void HelpWindow_SetMessageWindowFlagNine();
extern void HelpWindow_CreateFromRequest();
extern void HelpWindow_RequestClose();
extern void HelpWindow_UpdateFromRequest();

u32 ItemMenu_UpdateAbilityPreviewHelp(ItemAbilityPreviewHelpWindow *previewPanel, u32 abilityId, s32 toggleRequested, s32 b)
{
    u16 messageId;
    ItemAbilityPreviewHelpRequest helpRequest;
    if (HelpWindow_IsClosed() != 0) {
        if (toggleRequested == 0 && b == 0) goto ret0;
        messageId = abilityId + 0x7918;
        if (messageId == 0xffff) {
            Sound_PlayMenuEffect(10);
            goto ret0;
        }
        MI_CpuFill8(&helpRequest, 0, 6);
        helpRequest.windowVerticalOffset = -16;
        helpRequest.contentId = messageId;
        helpRequest.isMessage = 1;
        HelpWindow_SetMessageWindowFlagNine(1);
        HelpWindow_CreateFromRequest(&helpRequest);
        previewPanel->currentHelpMessageId = messageId;
        return 3;
    }
    if (HelpWindow_IsReady() == 0) goto ret0;
    if (toggleRequested != 0 && b == 0) {
        HelpWindow_RequestClose();
        return 6;
    }
    messageId = abilityId + 0x7918;
    if (previewPanel->currentHelpMessageId != messageId && messageId != 0xffff) {
        MI_CpuFill8(&helpRequest, 0, 6);
        helpRequest.windowVerticalOffset = -16;
        helpRequest.contentId = messageId;
        helpRequest.isMessage = 1;
        HelpWindow_UpdateFromRequest(&helpRequest);
        previewPanel->currentHelpMessageId = messageId;
    }
    return 3;
ret0:
    return 0;
}

typedef struct {
    u32 f0;
    u16 abilityId;
    u16 pad;
    u32 f8;
} ItemAbilityPreviewControlEntry;

typedef struct {
    u8 pad[0x80];
    u8 *previewStorage;
    u8 pad2[0x1d8 - 0x84];
    u32 f1d8;
} ItemAbilityPreviewControlWindow;

typedef struct {
    u32 f0;
    u32 eventCode;
    s32 selectionIndex;
} ItemAbilityPreviewControlEvent;


u32 ItemMenu_HandleAbilityPreviewControlEvent(ItemAbilityPreviewControlWindow *previewPanel, ItemAbilityPreviewControlEvent *event)
{
    ItemAbilityPreviewControlEntry *selectedRow = (ItemAbilityPreviewControlEntry *)(previewPanel->previewStorage + 0x6a0) + (event->selectionIndex + 1);
    s32 toggleRequested = 1;
    if (event->eventCode != 0x8003) toggleRequested = 0;
    if (previewPanel->f1d8 != 0) {
        if (HelpWindow_IsClosed() != 0) toggleRequested = 1;
    }
    return ItemMenu_UpdateAbilityPreviewHelp((ItemAbilityPreviewHelpWindow *)previewPanel, selectedRow->abilityId, toggleRequested, 0);
}


typedef struct {
    u8 pad[0x7c];
    UiList *abilityList;
    u8 *previewStorage;
    u8 pad2[0x8c - 0x84];
    u8 hitRects[0x1d2 - 0x8c];
    u16 lastLifecycleMessageId;
    u8 pad3[2];
    s8 helpWaitState;
    u8 inputEnableRequested;
} ItemAbilityPreviewMessageWindow;

typedef struct {
    u32 messageId;
    u32 eventCode;
    s32 f8;
} ItemAbilityPreviewWindowMessage;

extern void HitRects_Register();
extern void HitRects_Unregister();
extern void UiTextPanel_HideById();



extern s32 Touch_GetFlags();
extern s32 UiTextPanel_GetTouchStateById();
extern s32 UiList_HandleInput();
extern void UiList_SendIndexedControlEvent();
extern void UiObj_RequestDestroy(UiObj *object);
extern u32 Stub_ReturnZero();

u32 ItemMenu_HandleAbilityPreviewMessage(ItemAbilityPreviewMessageWindow *previewPanel, ItemAbilityPreviewWindowMessage *message)
{
    switch (message->messageId) {
    case 1:
        ItemMenu_InitializeAbilityPreview((ItemAbilityPreviewInitializationPrefixView *)previewPanel);
        previewPanel->lastLifecycleMessageId = message->messageId;
        break;
    case 3:
        ItemMenu_RebuildAbilityPreview((ItemAbilityPreviewPanelPrefixView *)previewPanel);
        previewPanel->lastLifecycleMessageId = message->messageId;
        break;
    case 5:
        HitRects_Register(previewPanel->hitRects);
        UiObj_SetHitTestEnabled(previewPanel->abilityList, 1);
        previewPanel->lastLifecycleMessageId = message->messageId;
        break;
    case 4:
        HitRects_Unregister(previewPanel->hitRects);
        if (HelpWindow_IsReady() != 0) {
            HelpWindow_RequestClose();
            previewPanel->helpWaitState = 6;
        }
        UiObj_SetHitTestEnabled(previewPanel->abilityList, 0);
        UiTextPanel_HideById(0x48);
        previewPanel->lastLifecycleMessageId = message->messageId;
        break;
    case 6:
        if (previewPanel->previewStorage != 0) {
            Mem_Free(previewPanel->previewStorage);
            previewPanel->previewStorage = 0;
        }
        previewPanel->lastLifecycleMessageId = message->messageId;
        break;
    case 12: {
        s32 pressedKeys = Pad_GetPressed();
        s32 navigationKeys = Pad_GetRepeat();
        s32 heldKeys = Pad_GetHeld();
        s32 touchFlags = Touch_GetFlags();
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x48) == 3) {
                pressedKeys = 0x800;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                pressedKeys = 0x100;
            }
        }
        if (UiList_HandleInput(previewPanel->abilityList, pressedKeys, navigationKeys, heldKeys, touchFlags) == 0) {
            if (pressedKeys & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(previewPanel->abilityList, 0x8003);
                if (previewPanel->abilityList != 0) previewPanel->abilityList->inputEnabled = 0;
            } else if (pressedKeys & 0x100) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(previewPanel->abilityList, 0x8002);
            }
        }
        break;
    }
    case 8:
        if (previewPanel->helpWaitState != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                previewPanel->helpWaitState = 0;
            }
        }
        if (previewPanel->helpWaitState == 0) {
            if (previewPanel->abilityList != 0) previewPanel->abilityList->inputEnabled = 1;
        }
        if (previewPanel->inputEnableRequested == 0) {
            if (previewPanel->abilityList != 0) previewPanel->abilityList->inputEnabled = 0;
        }
        break;
    case 13:
        switch (message->eventCode - 0x8000) {
        case 0:
        case 3:
            previewPanel->helpWaitState = ItemMenu_HandleAbilityPreviewControlEvent((ItemAbilityPreviewControlWindow *)previewPanel, (ItemAbilityPreviewControlEvent *)message);
            break;
        case 1:
            return 1;
        case 2:
            UiObj_RequestDestroy((UiObj *)previewPanel);
            break;
        }
        break;
    case 2:
        previewPanel->lastLifecycleMessageId = message->messageId;
        break;
    default:
        return Stub_ReturnZero(previewPanel, 0);
    }
    return 0;
}


extern u32 UiObj_Create();
extern void Msg_LoadGroup();
extern s32 MsgGroup_GetLoadState();
extern s32 ItemInfo_GetSharedTexturePaletteSource();
extern s32 ItemInfo_GetSharedGraphicsData();
extern void UiObj_ShowTree();
extern s32 UiObj_TestRegistryAbsence();
extern void MsgGroup_Unload();
extern void Task_Kill();

void ItemMenu_RunAbilityPreviewTask(ItemAbilityPreviewSchedulerTask *task)
{
    ItemAbilityPreviewContext *context = gItemMenuAbilityPreviewContext;
    switch (task->state) {
    case 0:
        if (context->previewPanelAddress == 0) {
            context->previewPanelAddress = UiObj_Create(0, 0x1dc, ItemMenu_HandleAbilityPreviewMessage, 0);
        }
        Msg_LoadGroup(5, 0x1f, 1);
        task->state = 1;
        break;
    case 1:
        if (MsgGroup_GetLoadState(0x1f) != 2) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        if (ItemInfo_GetSharedTexturePaletteSource() == 0) return;
        if (ItemInfo_GetSharedGraphicsData() == 0) return;
        UiObj_ShowTree(context->previewPanelAddress);
        task->state = 2;
        break;
    case 2:
        if (UiObj_TestRegistryAbsence(context->previewPanelAddress) == 0) return;
        context->previewPanelAddress = 0;
        MsgGroup_Unload(0x1f);
        if (context->task != 0) {
            Task_Kill(context->task);
            context->task = 0;
        }
        task->state = 3;
        break;
    }
}

// linker-alias: gItemMenuAbilityPreviewTextureKeyStorage gItemMenuAbilityPreviewDslNameStorage 0x8 .data
char gItemMenuAbilityPreviewDslNameStorage[28] =
    "hensei\0\0"
    "shop_icons";
