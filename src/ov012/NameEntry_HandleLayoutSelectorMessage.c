#include "name_entry_input_presets.h"

typedef struct NameEntryLayoutSelectorMessagePrefixView {
    s32 messageId;
    NameEntryLayoutSelectorInitArgs *initArgs;
} NameEntryLayoutSelectorMessagePrefixView;



extern UiLayoutHeader *UiElements_BuildFromLayout(void *, void *, u32, void *);
extern void UiObj_SetRect(NameEntryLayoutSelectorWindow *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(NameEntryLayoutSelectorWindow *, UiTransitionPreset *);
extern void UiObj_ShowTree(NameEntryLayoutSelectorWindow *);
extern void UiObj_HideTree(NameEntryLayoutSelectorWindow *);
extern void UiObj_Destroy(NameEntryLayoutSelectorWindow *);
extern s32 Stub_ReturnZero(NameEntryLayoutSelectorWindow *, u32);
extern void NameEntry_AddLayoutSelectorHitRects(NameEntryLayoutSelectorWindow *);
extern void NameEntry_SetLayoutSelectorSelection(NameEntryLayoutSelectorWindow *, u32);
extern void NameEntry_SetLayoutSelectorFocus(NameEntryLayoutSelectorWindow *, s32);

static inline UiLayoutHeader *func_sel(NameEntryLayoutSelectorWindow *window, void *layoutResource) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(&window->header.object.elementStorage, layoutResource, 0xd, window);
}

s32 NameEntry_HandleLayoutSelectorMessage(NameEntryLayoutSelectorWindow *window, NameEntryLayoutSelectorMessagePrefixView *message)
{
    NameEntryLayoutSelectorInitArgs *initArgs;
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitionPreset;

    switch (message->messageId) {
    case 1:
        initArgs = message->initArgs;
        window->inputFlagsWord = 0;
        window->nameEntryMode = initArgs->nameEntryMode;
        window->selectedLayoutIndex = 4;
        window->focusedLayoutIndex = -1;
        window->parentWindow = initArgs->parentWindow;
        layoutRect = func_sel(window, initArgs->layoutResource);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        NameEntry_AddLayoutSelectorHitRects(window);
        NameEntry_SetLayoutSelectorSelection(window, initArgs->selectedLayoutIndex);
        NameEntry_SetLayoutSelectorFocus(window, initArgs->initialFocusIndex);
        if (window != 0) window->inputBlocked = 1;
        transitionPreset = gNameEntryLayoutSelectorTransitions;
        UiObj_ConfigureTransitions(window, &transitionPreset);
        UiObj_ShowTree(window);
        if (window != 0) window->header.object.renderDepthBase = 0x4e20;
        break;
    case 5:
        window->header.lifecycle.ready = 1;
        break;
    case 8:
        if (window->header.lifecycle.closeRequested) {
            UiObj_HideTree(window);
            window->header.lifecycle.closeRequested = 0;
        }
    case 12:
        if (window == 0) break;
        break;
    case 6:
        window->header.lifecycle.closed = 1;
        if (window->header.lifecycle.destroyWhenClosed) UiObj_Destroy(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
