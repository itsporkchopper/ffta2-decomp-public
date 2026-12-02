#include "ui_object.h"
#include "ui_list.h"

typedef struct { u16 a, b; } ItemListPanelTransitionHalfwordPair;

typedef struct { ItemListPanelTransitionHalfwordPair transitionHalfwordPairs[4]; } ItemListPanelTransitionPairStorage;

typedef struct {
    UiObj base;
    u8 itemSelectObjectKind;
    u8 pad7d[3];
    u32 ready : 1;
    s32 closeRequested : 1;
    u32 closeRequestLatched : 1;
    u32 closed : 1;
    s32 destroyOnClose : 1;
    u8 b84;
    u8 pad85[0x98 - 0x85];
    u8 hitRectStorage[0x14c];
    void *itemIconPixelBuffer;
    UiList *listWidget;
    struct ItemListParentPrefixView *parentObject;
} ItemListPanelStateView;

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

extern const ItemListPanelTransitionPairStorage gItemSelectListPanelTransitionPreset;
extern s32 ItemSelect_DrawItemListRow();
struct UiObjectMessageHandlerPrefixView;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, void *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(void *listWidget, void *drawCallback);
extern s32 ResourceLoad_GetItemIconTexture(u32 resourceLoaderAddress);
extern void UiImage_SetTexture(void *imageElement, s32 textureResourceAddress);
extern void *Mem_AllocFromHeap(s32 heapId, s32 sizeBytes, s32 unusedParameter, s32 fromFront);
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
extern s32 UiObj_CallHandler(struct UiObjectMessageHandlerPrefixView *object, void *message);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleListPanelMessage(ItemListPanelStateView *listPanel, ItemListPanelMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1: {
        ItemListPanelCreationArgs *creationArgs;
        UiLayoutHeader *layoutHeader;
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
            layoutHeader = UiElements_BuildFromLayout(&listPanel->base.elementStorage, layoutResource, 0xd, listPanel);
        }
        listPanel->listWidget = ((UiChildListElement *)UiElement_FindById(&listPanel->base.elementStorage, 0x2b))->childList;
        UiList_SetItemDrawCallback(listPanel->listWidget, ItemSelect_DrawItemListRow);
        if (listPanel->listWidget != 0) listPanel->listWidget->confirmSoundId = -1;
        parentObject = creationArgs->parentObject;
        listPanel->parentObject = parentObject;
        cancelTouchPanelId = parentObject->cancelTouchPanelId;
        if (listPanel->listWidget != 0) listPanel->listWidget->cancelTextPanelId = cancelTouchPanelId;
        *(u32 *)((u8 *)listPanel + 0x80) = 0;
        UiElement_FindById(&listPanel->base.elementStorage, 0x2a)->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        itemIconTextureAddress = ResourceLoad_GetItemIconTexture(creationArgs->resourceLoaderAddress);
        UiImage_SetTexture(UiElement_FindById(&(listPanel->listWidget ? listPanel->listWidget->renderObject : 0)->elementStorage, 0x10), itemIconTextureAddress);
        listPanel->itemIconPixelBuffer = Mem_AllocFromHeap(5, 0x400, 5, 0);
        UiObj_SetRect(listPanel, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        ItemSelect_SetListContents(listPanel, creationArgs->listContentsAddress);
        UiList_InitHitRects(listPanel->listWidget, listPanel->hitRectStorage, 0xffff, 0);
        transitionPair = gItemSelectListPanelTransitionPreset;
        UiObj_ConfigureTransitions(listPanel, &transitionPair);
        UiObj_ShowTree(listPanel);
        break;
    }
    case 5:
        HitRects_Register(listPanel->hitRectStorage);
        listPanel->ready = 1;
        break;
    case 8:
        if (listPanel->closeRequested) {
            UiObj_HideTree(listPanel);
            listPanel->closeRequested = 0;
        }
        break;
    case 13:
        return UiObj_CallHandler((struct UiObjectMessageHandlerPrefixView *)listPanel->parentObject, message);
    case 4:
        HitRects_Unregister(listPanel->hitRectStorage);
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

const ItemListPanelTransitionPairStorage gItemSelectListPanelTransitionPreset = { { { 10, 0 }, { 192, 0 }, { 15, 0 }, { 192, 0 } } };
