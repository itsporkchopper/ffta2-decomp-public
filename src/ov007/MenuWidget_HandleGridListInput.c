#include "pad.h"
#include "menu_widget_grid.h"
#include "ui_list.h"

extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 panelId);
extern BOOL Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern BOOL HitRects_HasOtherHitAt(u32 excludedHitRects, u32 x, u32 y);
extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern void UiList_HandleInput(UiList *list, u32 keyMask, u32 navigationKeys, u32 d, u32 touchInputBits);

void MenuWidget_HandleGridListInput(MenuWidgetEntryGrid *grid)
{
    u16 pressedKeys;
    u16 repeatKeys;
    MenuWidgetMaskedIconList *iconGrid;
    s32 col;
    u32 touchFlags;
    u32 touchReleased;
    s32 row;
    u32 heldKeys;
    u8 touchX;
    u8 touchY;

    pressedKeys = Pad_GetPressed();
    repeatKeys = Pad_GetRepeat();
    heldKeys = Pad_GetHeld();
    touchFlags = Touch_GetFlags();
    iconGrid = grid->maskedIconList;

    if (iconGrid == 0) {
        return;
    }
    if (iconGrid->inputFlags.inputReady == 0) {
        return;
    }
    if (iconGrid->inputFlags.inputSuppressed != 0) {
        return;
    }
    if (iconGrid->list == 0) {
        return;
    }
    touchReleased = touchFlags & 2;
    if (touchReleased) {
        if (UiTextPanel_GetTouchStateById(0x71) == 3) {
            pressedKeys = 2;
        }
    }
    if (pressedKeys == 0 && (touchFlags & 0xe) != 0) {
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            if (HitRects_HasOtherHitAt(0, touchX, touchY) == 0) {
                UiList *listState;
                s32 selectedCellIndex;
                s32 selectedColumn;
                s32 selectedRow;
                u32 touchPressed;
                col = _s32_div_f(touchX - iconGrid->originX - iconGrid->widget.object.x, iconGrid->cellWidth);
                row = _s32_div_f(touchY - iconGrid->originY - iconGrid->widget.object.y, iconGrid->cellHeight);
                listState = iconGrid->list;
                selectedCellIndex = listState ? listState->scrollColumn + listState->cursorColumn + listState->columnCount * (listState->scrollRow + listState->cursorRow) : 0;
                selectedColumn = selectedCellIndex % 20;
                selectedRow = selectedCellIndex / 20;
                touchPressed = touchFlags & 4;
                if (touchPressed) {
                    grid->touchStartCellIndex = selectedCellIndex;
                }
                if (selectedCellIndex != grid->touchStartCellIndex) {
                    grid->touchStartCellIndex = -1;
                }
                if (selectedColumn != col) {
                    if (touchPressed) {
                        if (selectedColumn > col) {
                            pressedKeys |= 0x20;
                        } else {
                            pressedKeys |= 0x10;
                        }
                    }
                    if (selectedColumn > col) {
                        repeatKeys |= 0x20;
                    } else {
                        repeatKeys |= 0x10;
                    }
                }
                if (selectedRow != row) {
                    if (touchPressed) {
                        if (selectedRow > row) {
                            pressedKeys |= 0x40;
                        } else {
                            pressedKeys |= 0x80;
                        }
                    }
                    if (selectedRow > row) {
                        repeatKeys |= 0x40;
                    } else {
                        repeatKeys |= 0x80;
                    }
                }
                if (touchReleased) {
                    if (grid->touchStartCellIndex == selectedCellIndex) {
                        pressedKeys = 1;
                        repeatKeys = pressedKeys;
                    }
                }
            }
        }
    }
    UiList_HandleInput(iconGrid->list, pressedKeys, repeatKeys, heldKeys, touchFlags);
}
