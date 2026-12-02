#include "menu_widget_list_preset.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "menu_widget_kinds.h"

extern void MenuWidget_RebuildAndSortContentLists(MenuWidgetListSelectionHost *window, u16 *preferredValues);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);

void MenuWidget_RefreshListSelectionRecords(MenuWidgetListSelectionHost *window)
{
    u16 previousRowOffsets[3];
    u16 selectedValues[3];
    s32 recordIndex;
    s32 candidateVisibleBase;
    s32 visibleRowCount;
    MenuWidgetListSelectionRecord *record;
    MenuWidgetListSelectionWorkspace *recordsBeforeRefresh;
    MenuWidgetListSelectionWorkspace *recordsAfterRefresh;
    switch (window->presetIndex) {
    case 0:
    case 4:
    case 5:
        recordIndex = 0;
        goto c1;
b1:
        record = &recordsBeforeRefresh->records[recordIndex];
        {
            u16 selectedIndex = record->selectedIndex;
            u8 *payload = record->values;
            u16 previousRowOffset = record->selectionRowOffset;
            u16 selectedValue = payload[selectedIndex];
            previousRowOffsets[recordIndex] = previousRowOffset;
            selectedValues[recordIndex] = selectedValue;
        }
        recordIndex++;
c1:
        recordsBeforeRefresh = window->selectionWorkspace;
        if (recordIndex < recordsBeforeRefresh->recordCount) goto b1;
        break;
    case 1:
    case 2:
        recordIndex = 0;
        goto c2;
b2:
        record = &recordsBeforeRefresh->records[recordIndex];
        {
            u16 selectedIndex = record->selectedIndex;
            u16 *payload = (u16 *)record->values;
            u16 previousRowOffset = record->selectionRowOffset;
            u16 selectedValue = payload[selectedIndex];
            previousRowOffsets[recordIndex] = previousRowOffset;
            selectedValues[recordIndex] = selectedValue;
        }
        recordIndex++;
c2:
        recordsBeforeRefresh = window->selectionWorkspace;
        if (recordIndex < recordsBeforeRefresh->recordCount) goto b2;
        break;
    }
    MenuWidget_RebuildAndSortContentLists(window, selectedValues);
    recordIndex = 0;
    goto c3;
b3:
    record = &recordsAfterRefresh->records[recordIndex];
    candidateVisibleBase = record->selectedIndex - previousRowOffsets[recordIndex];
    visibleRowCount = gMenuWidgetListPresetVisibleRowCountBase[window->presetIndex].visibleRowCount;
    if (candidateVisibleBase < 0 || record->valueCount <= visibleRowCount) {
        record->firstVisibleIndex = 0;
    } else if (candidateVisibleBase + visibleRowCount >= record->valueCount) {
        record->firstVisibleIndex = record->valueCount - visibleRowCount;
    } else {
        record->firstVisibleIndex = candidateVisibleBase;
    }
    record->selectionRowOffset = record->selectedIndex - record->firstVisibleIndex;
    recordIndex++;
c3:
    recordsAfterRefresh = window->selectionWorkspace;
    if (recordIndex < recordsAfterRefresh->recordCount) goto b3;
    {
        MenuWidgetList *contentList = window->contentList;
        if (contentList != 0) {
            UiList *listState = contentList->listState;
            if (listState != 0) {
                UiObj *renderObject = listState->renderObject;
                if (renderObject != 0) {
                    UiElements_ClearTextUploadMarks(&renderObject->elementStorage);
                }
            }
        }
    }
}
