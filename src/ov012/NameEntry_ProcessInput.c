#include "pad.h"
#include "name_entry.h"

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern s32 HitRects_HasOtherHitAt(void *, u32, u32);
extern void Touch_SuppressRelease(void);
extern void UiObj_SendControlEvent(NameEntryKeyboardWindow *, u32, s32);
extern void NameEntry_HandleLayoutSelectionRequest(NameEntryWindow *, u32, u32);
extern void NameEntry_DispatchInputCommand(NameEntryWindow *, u32);
extern void NameEntry_UpdateTextSlotSelection(NameEntryTextSlotsWindow *, s32);
extern void NameEntry_SetInputFocus(NameEntryWindow *, u32, s32);
extern void NameEntry_ProcessKeyboardInput(NameEntryKeyboardWindow *);
extern void NameEntry_ProcessLayoutSelectorPadInput(NameEntryLayoutSelectorWindow *);
extern void NameEntry_ProcessActionPadInput(NameEntryActionWindow *);

void NameEntry_ProcessInput(NameEntryWindow *window)
{
    NameEntryKeyboardWindow *keyboard = window->keyboard;
    u32 keys;
    s32 keyboardRowIndex;
    u8 touchX, touchY;
    s32 r4, otherHitFound;

    if (window->lifecycleState != NAME_ENTRY_STATE_INPUT) return;
    keys = Pad_GetPressed();
    if (Touch_GetFlags() & 4) {
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            r4 = HitRects_FindAt(window->hitRects, touchX, touchY, 4);
            otherHitFound = HitRects_HasOtherHitAt(window->hitRects, touchX, touchY);
            if (r4 != -1 && otherHitFound == 0) {
                switch (r4) {
                case 0:
                case 1:
                case 2:
                    NameEntry_HandleLayoutSelectionRequest(window, 0x10000005, r4);
                    return;
                case 4:
                    NameEntry_DispatchInputCommand(window, 0x10000000);
                    Touch_SuppressRelease();
                    return;
                case 3:
                    NameEntry_DispatchInputCommand(window, 0x0fffffff);
                    return;
                default:
                    NameEntry_UpdateTextSlotSelection(window->textSlots, r4 - 5);
                    return;
                }
            }
            if (keyboard != 0) {
                s32 touchInsideKeyboard;
                s32 touchYForGrid = touchY;
                s32 keyboardLeft;
                s32 touchXForGrid = touchX;
                s32 maximumKeyboardColumn;
                u32 fl;
                keyboardLeft = keyboard->listOriginX;
                if (touchXForGrid < keyboardLeft || touchXForGrid > keyboard->listEndX) touchInsideKeyboard = 0;
                else if (touchYForGrid < keyboard->listOriginY || touchYForGrid > keyboard->listEndY) touchInsideKeyboard = 0;
                else touchInsideKeyboard = 1;
                if (touchInsideKeyboard != 0) {
                    UiList *keyboardList = keyboard->keyboardList;
                    keyboardRowIndex = (touchYForGrid - keyboard->listOriginY) / keyboardList->cellHeight;
                    r4 = (touchXForGrid - keyboardLeft) / keyboardList->cellWidth;
                    if (keyboardRowIndex > keyboard->visibleRowCount - 1) keyboardRowIndex = keyboard->visibleRowCount - 1;
                    fl = keyboard->inputFlagsWord | 4;
                    maximumKeyboardColumn = keyboard->visibleColumnCount - 1;
                    if (r4 > maximumKeyboardColumn) r4 = maximumKeyboardColumn;
                    keyboard->inputFlagsWord = fl;
                    UiObj_SendControlEvent(keyboard, 0x8000, keyboardRowIndex * keyboard->visibleColumnCount + r4);
                    UiObj_SendControlEvent(keyboard, 0x8001, keyboardRowIndex * keyboard->visibleColumnCount + r4);
                    NameEntry_SetInputFocus(window, 0, (u32)keyboardRowIndex | ((u32)r4 << 16));
                    return;
                }
            }
        }
    }
    if (keys & 0x400) {
        NameEntry_DispatchInputCommand(window, 0x10000000);
    } else if (keys & 2) {
        NameEntry_DispatchInputCommand(window, 0x0fffffff);
    } else if (keys & 0x200) {
        NameEntry_DispatchInputCommand(window, 0x10000001);
    } else if (keys & 0x100) {
        NameEntry_DispatchInputCommand(window, 0x10000002);
    } else {
        switch (window->inputFocusGroup) {
        case 0:
            NameEntry_ProcessKeyboardInput(window->keyboard);
            break;
        case 1:
            NameEntry_ProcessLayoutSelectorPadInput(window->layoutSelector);
            break;
        case 2:
            NameEntry_ProcessActionPadInput(window->actions);
            break;
        case 3:
            NameEntry_UpdateTextSlotSelection(window->textSlots, -1);
            break;
        }
    }
}
