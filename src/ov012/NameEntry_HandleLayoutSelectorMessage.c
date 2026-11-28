#include "types.h"

typedef struct NameEntryLayoutSelectorWindowView {
    u8 pad0[0x24];
    u8 sub[0x80 - 0x24];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closeStarted : 1;
    s32 closeComplete : 1;
    s32 destroyAfterClose : 1;
    s32 fpad : 27;
    u8 nameEntryMode;
    u8 selectedLayoutIndex;
    u8 pad1[2];
    s32 focusedLayoutIndex;
    s32 inputBlocked : 1;
    s32 gpad : 31;
    u32 parentWindowAddress;
} NameEntryLayoutSelectorWindowView;

typedef struct NameEntryLayoutSelectorInitArgs {
    u8 nameEntryMode;
    u8 selectedLayoutIndex;
    u8 pad[2];
    s32 initialFocusIndex;
    u32 layoutResourceAddress;
    u32 parentWindowAddress;
} NameEntryLayoutSelectorInitArgs;

typedef struct NameEntryLayoutSelectorMessagePrefixView {
    s32 messageId;
    NameEntryLayoutSelectorInitArgs *initArgs;
} NameEntryLayoutSelectorMessagePrefixView;

typedef struct NameEntryLayoutSelectorLayoutRectPrefixView {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} NameEntryLayoutSelectorLayoutRectPrefixView;

typedef struct NameEntryLayoutSelectorTransitionPresetStorage {
    u16 descriptorHalfwords[8];
} NameEntryLayoutSelectorTransitionPresetStorage;

extern NameEntryLayoutSelectorTransitionPresetStorage gNameEntryLayoutSelectorTransitions;

extern NameEntryLayoutSelectorLayoutRectPrefixView *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(NameEntryLayoutSelectorWindowView *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(NameEntryLayoutSelectorWindowView *, NameEntryLayoutSelectorTransitionPresetStorage *);
extern void UiObj_ShowTree(NameEntryLayoutSelectorWindowView *);
extern void UiObj_HideTree(NameEntryLayoutSelectorWindowView *);
extern void UiObj_Destroy(NameEntryLayoutSelectorWindowView *);
extern s32 Stub_ReturnZero(NameEntryLayoutSelectorWindowView *, u32);
extern void NameEntry_AddLayoutSelectorHitRects(NameEntryLayoutSelectorWindowView *);
extern void NameEntry_SetLayoutSelectorSelection(NameEntryLayoutSelectorWindowView *, u32);
extern void NameEntry_SetLayoutSelectorFocus(NameEntryLayoutSelectorWindowView *, s32);

static inline NameEntryLayoutSelectorLayoutRectPrefixView *func_sel(NameEntryLayoutSelectorWindowView *window, u32 layoutResourceAddress) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(window->sub, layoutResourceAddress, 0xd, window);
}

s32 NameEntry_HandleLayoutSelectorMessage(NameEntryLayoutSelectorWindowView *window, NameEntryLayoutSelectorMessagePrefixView *message)
{
    NameEntryLayoutSelectorInitArgs *initArgs;
    NameEntryLayoutSelectorLayoutRectPrefixView *layoutRect;
    NameEntryLayoutSelectorTransitionPresetStorage transitionPreset;

    switch (message->messageId) {
    case 1:
        initArgs = message->initArgs;
        *(u32 *)((u8 *)window + 0x8c) = 0;
        window->nameEntryMode = initArgs->nameEntryMode;
        window->selectedLayoutIndex = 4;
        window->focusedLayoutIndex = -1;
        window->parentWindowAddress = initArgs->parentWindowAddress;
        layoutRect = func_sel(window, initArgs->layoutResourceAddress);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        NameEntry_AddLayoutSelectorHitRects(window);
        NameEntry_SetLayoutSelectorSelection(window, initArgs->selectedLayoutIndex);
        NameEntry_SetLayoutSelectorFocus(window, initArgs->initialFocusIndex);
        if (window != 0) window->inputBlocked = 1;
        transitionPreset = gNameEntryLayoutSelectorTransitions;
        UiObj_ConfigureTransitions(window, &transitionPreset);
        UiObj_ShowTree(window);
        if (window != 0) *(u32 *)((u8 *)window + 0x70) = 0x4e20;
        break;
    case 5:
        window->ready = 1;
        break;
    case 8:
        if (window->closeRequested) {
            UiObj_HideTree(window);
            window->closeRequested = 0;
        }
    case 12:
        if (window == 0) break;
        break;
    case 6:
        window->closeComplete = 1;
        if (window->destroyAfterClose) UiObj_Destroy(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
