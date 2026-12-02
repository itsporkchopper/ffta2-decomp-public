#include "ui_object.h"

typedef struct { u16 a, b; } ItemHelpPanelTransitionHalfwordPair;

typedef struct { ItemHelpPanelTransitionHalfwordPair transitionHalfwordPairs[4]; } ItemHelpPanelTransitionPairStorage;

typedef struct {
    UiObj base;
    u8 itemSelectObjectKind;
    u8 pad7d[3];
    u32 ready : 1;
    s32 closeRequested : 1;
    u32 closeRequestLatched : 1;
    u32 closed : 1;
    s32 destroyOnClose : 1;
} ItemHelpPanelStatePrefixView;

typedef struct {
    u32 messageId;
    u32 argument0;
} ItemHelpPanelMessagePrefixView;

typedef struct {
    u16 itemId;
    u16 pad;
    void *layoutResource;
} ItemHelpPanelCreationArgsView;


extern const ItemHelpPanelTransitionPairStorage gItemSelectHelpPanelTransitionStorage;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, void *parentObject);
extern void ItemSelect_SetItemHelp(void *helpPanel, u32 itemId);
extern void UiObj_SetRect(void *object, s16 xPosition, s16 yPosition, s32 width, u16 height);
extern void UiObj_ConfigureTransitions(void *object, void *descriptors);
extern void UiObj_ShowTree(void *object);
extern void UiObj_Destroy(void *object);
extern void UiObj_HideTree(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleHelpPanelEvent(ItemHelpPanelStatePrefixView *helpPanel, ItemHelpPanelMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1: {
        ItemHelpPanelCreationArgsView *creationArgs;
        UiLayoutHeader *layoutHeader;
        ItemHelpPanelTransitionPairStorage transitionPair;
        void *layoutResource;
        creationArgs = (ItemHelpPanelCreationArgsView *)message->argument0;
        helpPanel->itemSelectObjectKind = 0x16;
        layoutResource = creationArgs->layoutResource;
        if (helpPanel == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&helpPanel->base.elementStorage, layoutResource, 0x14, helpPanel);
        }
        *(u32 *)((u8 *)helpPanel + 0x80) = 0;
        ItemSelect_SetItemHelp(helpPanel, creationArgs->itemId);
        UiObj_SetRect(helpPanel, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionPair = gItemSelectHelpPanelTransitionStorage;
        UiObj_ConfigureTransitions(helpPanel, &transitionPair);
        UiObj_ShowTree(helpPanel);
        break;
    }
    case 5:
        helpPanel->ready = 1;
        break;
    case 8:
        if (helpPanel->closeRequested) {
            UiObj_HideTree(helpPanel);
            helpPanel->closeRequested = 0;
        }
        break;
    case 6:
        helpPanel->closed = 1;
        if (helpPanel->destroyOnClose) {
            UiObj_Destroy(helpPanel);
        }
        break;
    default:
        return Stub_ReturnZero(helpPanel, 0);
    }
    return 0;
}

const ItemHelpPanelTransitionPairStorage gItemSelectHelpPanelTransitionStorage = { { { 15, 0 }, { 96, 0 }, { 6, 0 }, { 96, 0 } } };
