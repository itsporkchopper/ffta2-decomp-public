#include "menu_widget_list_preset.h"
#include "menu_widget_kinds.h"

extern void UiList_ConfigureMinimumRowsAndItemCount(UiList *list, u32 rowCount);
extern void UiList_ConfigureGrid(UiList *list, s32 columnCount, s32 itemCount, s32 skipViewRefresh);
extern void UiList_SetVisibleRowCount(UiList *list, s32 rowCount);
extern void UiList_SetScrollAndSelection(UiList *listWidget, u32 firstVisibleIndex, u32 selectedIndex, u32 sendSelectionEvent);

void MenuWidget_ConfigureListRecordGrid(MenuWidgetList *window, MenuWidgetListSelectionRecord *record, u32 configureMinimumRows)
{
    s32 visibleRowCount;
    u32 selectedIndex;
    s16 tableIndex;
    if (configureMinimumRows != 0) {
        tableIndex = window->presetIndex;
        UiList_ConfigureMinimumRowsAndItemCount(window->listState, gMenuWidgetListPresetVisibleRowCountBase[tableIndex].visibleRowCount);
    }
    UiList_ConfigureGrid(window->listState, window->listState->columnCount, (s16)record->valueCount, 0);
    tableIndex = window->presetIndex;
    visibleRowCount = gMenuWidgetListPresetVisibleRowCountBase[tableIndex].visibleRowCount;
    if (visibleRowCount > record->valueCount) {
        visibleRowCount = (s16)record->valueCount;
    }
    UiList_SetVisibleRowCount(window->listState, visibleRowCount);
    if (record->valueCount <= visibleRowCount) {
        record->firstVisibleIndex = 0;
    } else if (record->valueCount - record->firstVisibleIndex < visibleRowCount) {
        record->firstVisibleIndex = record->valueCount - visibleRowCount;
    }
    if (record->selectionRowOffset == 0xff) {
        selectedIndex = record->selectedIndex;
    } else {
        selectedIndex = (u16)(record->firstVisibleIndex + record->selectionRowOffset);
    }
    if (selectedIndex >= record->valueCount) {
        selectedIndex = (u16)(record->valueCount - 1);
    }
    record->selectedIndex = selectedIndex;
    UiList_SetScrollAndSelection(window->listState, record->firstVisibleIndex, record->selectedIndex, 0);
}
