#include "types.h"

typedef struct { u8 pad[0x94]; s16 cellWidth; s16 cellHeight; } NameEntryKeyboardListCellGeometryPrefixView;
typedef struct {
    u8 pad[0x87];
    u8 visibleRowCount;
    u8 visibleColumnCount;
    u8 pad2[0x98 - 0x89];
    u32 f98;
    NameEntryKeyboardListCellGeometryPrefixView *keyboardList;
    u8 pad3[0xa4 - 0xa0];
    s32 listOriginX;
    s32 listOriginY;
    s32 listEndX;
    s32 listEndY;
} NameEntryInputKeyboardWindowPrefixView;
typedef struct {
    u8 pad[0x84];
    u8 lifecycleState;
    u8 pad2[3];
    u8 inputFocusGroup;
    u8 pad3[0x98 - 0x89];
    u8 f98[0x1e4 - 0x98];
    NameEntryInputKeyboardWindowPrefixView *keyboard;
    u32 pad4;
    void *layoutSelector;
    void *actions;
    void *textSlots;
} NameEntryInputWindowPrefixView;

extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern s32 HitRects_HasOtherHitAt(void *, u32, u32);
extern void Touch_SuppressRelease(void);
extern void UiObj_SendControlEvent(NameEntryInputKeyboardWindowPrefixView *, u32, s32);
extern void NameEntry_HandleLayoutSelectionRequest(NameEntryInputWindowPrefixView *, u32, u32);
extern void NameEntry_DispatchInputCommand(NameEntryInputWindowPrefixView *, u32);
extern void NameEntry_UpdateTextSlotSelection(void *, s32);
extern void NameEntry_SetInputFocus(NameEntryInputWindowPrefixView *, u32, s32);
extern void NameEntry_ProcessKeyboardInput(void *);
extern void NameEntry_ProcessLayoutSelectorPadInput(void *);
extern void NameEntry_ProcessActionPadInput(void *);

void NameEntry_ProcessInput(NameEntryInputWindowPrefixView *window)
{
    NameEntryInputKeyboardWindowPrefixView *keyboard = window->keyboard;
    u32 keys;
    s32 keyboardRowIndex;
    u8 touchX, touchY;
    s32 r4, otherHitFound;

    if (window->lifecycleState != 2) return;
    keys = Pad_GetPressed();
    if (Touch_GetFlags() & 4) {
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            r4 = HitRects_FindAt(window->f98, touchX, touchY, 4);
            otherHitFound = HitRects_HasOtherHitAt(window->f98, touchX, touchY);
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
                    NameEntryKeyboardListCellGeometryPrefixView *keyboardList = keyboard->keyboardList;
                    keyboardRowIndex = (touchYForGrid - keyboard->listOriginY) / keyboardList->cellHeight;
                    r4 = (touchXForGrid - keyboardLeft) / keyboardList->cellWidth;
                    if (keyboardRowIndex > keyboard->visibleRowCount - 1) keyboardRowIndex = keyboard->visibleRowCount - 1;
                    fl = keyboard->f98 | 4;
                    maximumKeyboardColumn = keyboard->visibleColumnCount - 1;
                    if (r4 > maximumKeyboardColumn) r4 = maximumKeyboardColumn;
                    keyboard->f98 = fl;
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
