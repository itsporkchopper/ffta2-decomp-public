#include "pad.h"
#include "name_entry.h"





extern s32 UiObj_CallHandler(NameEntryWindow *, s32 *);

void NameEntry_ProcessLayoutSelectorPadInput(NameEntryLayoutSelectorWindow *layoutSelectorWindow)
{
    s32 outgoingMessage[3];
    u32 pressedKeys = Pad_GetPressed();
    u32 repeatKeys = Pad_GetRepeat();
    s32 inputCommand = -1;
    if (layoutSelectorWindow->inputBlocked) return;
    if (layoutSelectorWindow->focusedLayoutIndex == -1) return;
    if (pressedKeys & 0x40) {
        outgoingMessage[0] = 0x14;
        outgoingMessage[1] = 1;
        outgoingMessage[2] = layoutSelectorWindow->focusedLayoutIndex;
        if (UiObj_CallHandler(layoutSelectorWindow->parentWindow, outgoingMessage) != 0) return;
    } else if (repeatKeys & 0x80) {
        outgoingMessage[0] = 0x14;
        outgoingMessage[1] = 0x10000 - inputCommand;
        outgoingMessage[2] = layoutSelectorWindow->focusedLayoutIndex;
        if (UiObj_CallHandler(layoutSelectorWindow->parentWindow, outgoingMessage) != 0) return;
    } else if (repeatKeys & 0x20) {
        if (layoutSelectorWindow->selectedLayoutIndex == 0) {
            if (pressedKeys & 0x20) inputCommand = 0x10000001;
        } else {
            inputCommand = 0x10000001;
        }
    } else if (repeatKeys & 0x10) {
        if (layoutSelectorWindow->selectedLayoutIndex == 2) {
            if (pressedKeys & 0x10) inputCommand = 0x10000002;
        } else {
            inputCommand = 0x10000002;
        }
    }
    if (inputCommand == -1) return;
    outgoingMessage[1] = inputCommand;
    outgoingMessage[0] = 0x12;
    UiObj_CallHandler(layoutSelectorWindow->parentWindow, outgoingMessage);
}
