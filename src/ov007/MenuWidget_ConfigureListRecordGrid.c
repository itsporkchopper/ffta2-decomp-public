#include "types.h"

typedef struct {
    u8 pad0;
    u8 selectionOffset;
    u16 valueCount;
    u16 visibleColumnBaseIndex;
    u16 selectedValueIndex;
} MenuWidgetListRecordPositionAccess;
typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
} MenuWidgetListColumnCountAccess;
typedef struct {
    u8 pad[0x84];
    u8 idx;
    u8 pad2[0x1d8 - 0x85];
    MenuWidgetListColumnCountAccess *listState;
} MenuWidgetListOwnerAccess;

extern u8 gMenuWidgetListPresetVisibleRowCountBase[];
extern void UiList_ConfigureMinimumRowsAndItemCount(MenuWidgetListColumnCountAccess *w, u32 v);
extern void UiList_ConfigureGrid(MenuWidgetListColumnCountAccess *w, s32 a, s32 b, s32 c);
extern void UiList_SetVisibleRowCount(MenuWidgetListColumnCountAccess *w, s32 v);
extern void UiList_SetScrollAndSelection(MenuWidgetListColumnCountAccess *w, u32 a, u32 b, u32 c);

void MenuWidget_ConfigureListRecordGrid(MenuWidgetListOwnerAccess *window, MenuWidgetListRecordPositionAccess *record, u32 flag)
{
    s32 visibleRowCount;
    u32 selectedIndex;
    s16 tableIndex;
    if (flag != 0) {
        tableIndex = window->idx;
        UiList_ConfigureMinimumRowsAndItemCount(window->listState, gMenuWidgetListPresetVisibleRowCountBase[tableIndex * 10]);
    }
    UiList_ConfigureGrid(window->listState, window->listState->columnCount, (s16)record->valueCount, 0);
    tableIndex = window->idx;
    visibleRowCount = gMenuWidgetListPresetVisibleRowCountBase[tableIndex * 10];
    if (visibleRowCount > record->valueCount) {
        visibleRowCount = (s16)record->valueCount;
    }
    UiList_SetVisibleRowCount(window->listState, visibleRowCount);
    if (record->valueCount <= visibleRowCount) {
        record->visibleColumnBaseIndex = 0;
    } else if (record->valueCount - record->visibleColumnBaseIndex < visibleRowCount) {
        record->visibleColumnBaseIndex = record->valueCount - visibleRowCount;
    }
    if (record->selectionOffset == 0xff) {
        selectedIndex = record->selectedValueIndex;
    } else {
        selectedIndex = (u16)(record->visibleColumnBaseIndex + record->selectionOffset);
    }
    if (selectedIndex >= record->valueCount) {
        selectedIndex = (u16)(record->valueCount - 1);
    }
    record->selectedValueIndex = selectedIndex;
    UiList_SetScrollAndSelection(window->listState, record->visibleColumnBaseIndex, record->selectedValueIndex, 0);
}
