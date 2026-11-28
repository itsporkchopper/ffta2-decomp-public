#include "types.h"

typedef struct { u16 a, b; } ItemListPanelTransitionHalfwordPair;

typedef struct { ItemListPanelTransitionHalfwordPair transitionHalfwordPairs[4]; } ItemListPanelTransitionPairStorage;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x58];
    u8 itemSelectObjectKind;
    u8 pad7d[3];
    u32 ready : 1;
    s32 closeRequested : 1;
    u32 closeRequestLatched : 1;
    u32 closed : 1;
    s32 destroyOnClose : 1;
    u8 b84;
    u8 pad85[0x98 - 0x85];
    u8 f98[0x14c];
    void *itemIconPixelBuffer;
    struct ItemListWidgetPrefixView *listWidget;
    struct ItemListParentPrefixView *parentObject;
} ItemListPanelStateView;

typedef struct ItemListWidgetPrefixView {
    u8 pad[0x7c];
    s32 rowRenderObjectAddress;
    u8 pad80[0xb9 - 0x80];
    s8 confirmSoundId;
    u8 pad_ba[5];
    u8 cancelTouchPanelId;
} ItemListWidgetPrefixView;

typedef struct ItemListParentPrefixView {
    u8 pad[0x408];
    u8 cancelTouchPanelId;
} ItemListParentPrefixView;

typedef struct {
    u32 messageId;
    u32 argument0;
} ItemListPanelMessagePrefixView;

typedef struct {
    u8 b0;
    u8 pad[3];
    s32 listContentsAddress;
    void *layoutResource;
    ItemListParentPrefixView *parentObject;
    u32 resourceLoaderAddress;
} ItemListPanelCreationArgs;

typedef struct {
    u8 pad[4];
    s16 layoutOriginX;
    s16 layoutOriginY;
    u16 layoutWidth;
    u16 layoutHeight;
} ItemListLayoutHeaderPrefixView;

typedef struct {
    u8 pad[8];
    u32 flagsAndWeights;
    u32 fc;
    u32 f10;
    void *runtimeData;
} ItemListElementPrefixView;

extern const ItemListPanelTransitionPairStorage gItemSelectListPanelTransitionPreset;
extern s32 ItemSelect_DrawItemListRow();

extern ItemListLayoutHeaderPrefixView *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, void *parentObject);
extern ItemListElementPrefixView *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(void *listWidget, void *drawCallback);
extern s32 ResourceLoad_GetItemIconTexture(u32 resourceLoaderAddress);
extern void UiImage_SetTexture(void *imageElement, s32 textureResourceAddress);
extern void *Mem_AllocFromHeap(s32 heapId, s32 sizeBytes, s32 c, s32 fromFront);
extern void Mem_Free(void *allocation);
extern void ItemSelect_SetListContents(void *listPanel, s32 contentsAddress);
extern void UiList_InitHitRects(void *listWidget, void *hitRectManager, s32 elementId, s32 skipHitRectPopulation);
extern void HitRects_Register(void *hitRectManager);
extern void HitRects_Unregister(void *hitRectManager);
extern void UiObj_SetRect(void *object, s16 xPosition, s16 yPosition, s32 width, u16 height);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *object);
extern void UiObj_Destroy(void *object);
extern void UiObj_HideTree(void *object);
extern u32 UiObj_CallHandler(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleListPanelMessage(ItemListPanelStateView *listPanel, ItemListPanelMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1: {
        ItemListPanelCreationArgs *creationArgs;
        ItemListLayoutHeaderPrefixView *layoutHeader;
        ItemListPanelTransitionPairStorage transitionPair;
        s32 itemIconTextureAddress;
        void *layoutResource;
        ItemListParentPrefixView *parentObject;
        u8 cancelTouchPanelId;
        creationArgs = (ItemListPanelCreationArgs *)message->argument0;
        listPanel->itemSelectObjectKind = 0x15;
        listPanel->b84 = creationArgs->b0;
        layoutResource = creationArgs->layoutResource;
        if (listPanel == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(listPanel->f24, layoutResource, 0xd, listPanel);
        }
        listPanel->listWidget = UiElement_FindById(listPanel->f24, 0x2b)->runtimeData;
        UiList_SetItemDrawCallback(listPanel->listWidget, ItemSelect_DrawItemListRow);
        if (listPanel->listWidget != 0) listPanel->listWidget->confirmSoundId = -1;
        parentObject = creationArgs->parentObject;
        listPanel->parentObject = parentObject;
        cancelTouchPanelId = parentObject->cancelTouchPanelId;
        if (listPanel->listWidget != 0) listPanel->listWidget->cancelTouchPanelId = cancelTouchPanelId;
        *(u32 *)((u8 *)listPanel + 0x80) = 0;
        UiElement_FindById(listPanel->f24, 0x2a)->flagsAndWeights &= ~0x400000;
        itemIconTextureAddress = ResourceLoad_GetItemIconTexture(creationArgs->resourceLoaderAddress);
        UiImage_SetTexture(UiElement_FindById((u8 *)(listPanel->listWidget ? listPanel->listWidget->rowRenderObjectAddress : 0) + 0x24, 0x10), itemIconTextureAddress);
        listPanel->itemIconPixelBuffer = Mem_AllocFromHeap(5, 0x400, 5, 0);
        UiObj_SetRect(listPanel, layoutHeader->layoutOriginX, layoutHeader->layoutOriginY, layoutHeader->layoutWidth, layoutHeader->layoutHeight);
        ItemSelect_SetListContents(listPanel, creationArgs->listContentsAddress);
        UiList_InitHitRects(listPanel->listWidget, listPanel->f98, 0xffff, 0);
        transitionPair = gItemSelectListPanelTransitionPreset;
        UiObj_ConfigureTransitions(listPanel, &transitionPair);
        UiObj_ShowTree(listPanel);
        break;
    }
    case 5:
        HitRects_Register(listPanel->f98);
        listPanel->ready = 1;
        break;
    case 8:
        if (listPanel->closeRequested) {
            UiObj_HideTree(listPanel);
            listPanel->closeRequested = 0;
        }
        break;
    case 13:
        return UiObj_CallHandler(listPanel->parentObject);
    case 4:
        HitRects_Unregister(listPanel->f98);
        break;
    case 6:
        listPanel->closed = 1;
        if (listPanel->destroyOnClose) {
            UiObj_Destroy(listPanel);
        }
        break;
    case 2:
        if (listPanel->itemIconPixelBuffer != 0) {
            if (listPanel->itemIconPixelBuffer != 0) Mem_Free(listPanel->itemIconPixelBuffer);
            listPanel->itemIconPixelBuffer = 0;
        }
        break;
    default:
        return Stub_ReturnZero(listPanel, 0);
    }
    return 0;
}
