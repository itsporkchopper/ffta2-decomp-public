#include "types.h"

typedef struct {
    u8 pad[0x88];
    u8 inputFocusGroup;
    u8 pad2[0x1e4 - 0x89];
    void *keyboard;
    u32 pad3;
    void *layoutSelector;
    void *actions;
    void *textSlots;
} NameEntryInputFocusAccess;

extern void NameEntry_SetKeyboardFocus(void *, u32, u32);
extern void NameEntry_SetLayoutSelectorFocus(void *, s32);
extern void NameEntry_SetActionFocus(void *, s32);
extern void NameEntry_SetTextSlotFocus(void *, s32);

void NameEntry_SetInputFocus(NameEntryInputFocusAccess *window, u32 focusGroup, s32 focusValue)
{
    s32 keyboardRow = -1;
    s32 keyboardColumn = -1;
    s32 layoutFocus = -1;
    s32 actionFocus = -1;
    s32 textSlotFocus = -1;
    switch (focusGroup) {
    case 0:
        keyboardRow = (u16)focusValue;
        keyboardColumn = (u16)(focusValue >> 16);
        break;
    case 1:
        layoutFocus = focusValue;
        break;
    case 2:
        actionFocus = focusValue;
        break;
    case 3:
        textSlotFocus = focusValue;
        break;
    }
    NameEntry_SetKeyboardFocus(window->keyboard, keyboardRow, keyboardColumn);
    NameEntry_SetLayoutSelectorFocus(window->layoutSelector, layoutFocus);
    NameEntry_SetActionFocus(window->actions, actionFocus);
    NameEntry_SetTextSlotFocus(window->textSlots, textSlotFocus);
    window->inputFocusGroup = focusGroup;
}
