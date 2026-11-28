#include "types.h"

typedef struct {
    u8 pad[4];
    s16 originX;
    s16 originY;
    u16 width;
    u16 height;
} W;

typedef struct {
    W *layoutResource;
    u32 jobLabelTexture;
    u32 itemIconTexture;
    u32 taskAddress;
    u32 previewPanelAddress;
    u16 itemId;
} ItemAbilityPreviewContextView;

typedef struct {
    u8 pad0[0x24];
    u8 base[0x58];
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

extern ItemAbilityPreviewContextView *gItemMenuAbilityPreviewContext;
extern u8 gItemMenuAbilityPreviewTransitions[];

extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 slotBlockCount);
extern W *UiElements_BuildFromLayout(void *elementStorage, W *layoutResource, u32 layoutId, void *parentObject);
extern u32 *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiObj_SetHitTestEnabled(u32 objectAddress, u32 enabled);
extern void UiList_SetItemDrawCallback(u32 listAddress, void *drawCallback);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void ItemMenu_DrawAbilityPreviewRow(void);

void ItemMenu_InitializeAbilityPreview(ItemAbilityPreviewInitializationPrefixView *previewPanel)
{
    W *w;
    w = gItemMenuAbilityPreviewContext->layoutResource;
    previewPanel->itemId = gItemMenuAbilityPreviewContext->itemId;
    previewPanel->jobLabelTexture = gItemMenuAbilityPreviewContext->jobLabelTexture;
    previewPanel->itemIconTexture = gItemMenuAbilityPreviewContext->itemIconTexture;
    previewPanel->helpMessageId = 0xffff;
    previewPanel->inputEnableRequested = 1;
    if (previewPanel != 0) {
        UiElements_SetTextBufferSlotBlockCount(previewPanel->base, 0);
    }
    if (previewPanel == 0) {
        w = 0;
    } else {
        w = UiElements_BuildFromLayout(previewPanel->base, w, 0x10, previewPanel);
    }
    previewPanel->abilityListAddress = UiElement_FindById(previewPanel->base, 0xb)[5];
    UiObj_SetHitTestEnabled(previewPanel->abilityListAddress, 0);
    UiList_SetItemDrawCallback(previewPanel->abilityListAddress, ItemMenu_DrawAbilityPreviewRow);
    UiObj_ConfigureTransitions(previewPanel, gItemMenuAbilityPreviewTransitions);
    UiObj_SetRect(previewPanel, w->originX, w->originY, w->width, w->height);
}
