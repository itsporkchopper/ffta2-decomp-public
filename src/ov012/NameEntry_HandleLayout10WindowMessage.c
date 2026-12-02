#include "name_entry_input_presets.h"

typedef struct NameEntryLayout10MessageView {
    s32 messageId;
    s32 nameEntryMode;
    s32 layoutResourceId;
} NameEntryLayout10MessageView;



extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(NameEntryPanelWindow *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(NameEntryPanelWindow *, UiTransitionPreset *);
extern void UiObj_ShowTree(NameEntryPanelWindow *);
extern void UiObj_HideTree(NameEntryPanelWindow *);
extern void UiObj_Destroy(NameEntryPanelWindow *);
extern s32 Stub_ReturnZero(NameEntryPanelWindow *, u32);

static inline UiLayoutHeader *func_sel(NameEntryPanelWindow *window, u32 layoutResourceId) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(&window->header.object.elementStorage, layoutResourceId, 0xa, window);
}

s32 NameEntry_HandleLayout10WindowMessage(NameEntryPanelWindow *window, NameEntryLayout10MessageView *message)
{
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitions;

    switch (message->messageId) {
    case 1:
        window->nameEntryMode = message->nameEntryMode;
        layoutRect = func_sel(window, message->layoutResourceId);
        window->header.lifecycleWord = 0;
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gNameEntryLayout10WindowTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window != 0) window->header.object.renderDepthBase = 0x5208;
        break;
    case 5:
        window->header.lifecycle.ready = 1;
        break;
    case 8:
        if (window->header.lifecycle.closeRequested) {
            UiObj_HideTree(window);
            window->header.lifecycle.closeRequested = 0;
        }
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
